// ON6DP: DX cluster window - see dxclusterwindow.h
#include "dxclusterwindow.h"
#include <QLabel>
#include <QCheckBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QSettings>
#include <QRegularExpression>
#include <QFontDatabase>
#include "Radio.hpp"

namespace
{
  int const MaxSpots = 500;

  // Mode by frequency when the comment does not name one: a simple IARU
  // Region 1 band plan, kHz. "RTTY" is the narrow-band data segment.
  struct Segment {double from; double to; char const * mode;};
  Segment const bandPlan[] = {
    {1810., 1838., "CW"}, {1838., 1843., "RTTY"}, {1843., 2000., "SSB"},
    {3500., 3570., "CW"}, {3570., 3600., "RTTY"}, {3600., 4000., "SSB"},
    {5351.5, 5366.5, "SSB"},
    {7000., 7040., "CW"}, {7040., 7060., "RTTY"}, {7060., 7300., "SSB"},
    {10100., 10130., "CW"}, {10130., 10150., "RTTY"},
    {14000., 14070., "CW"}, {14070., 14112., "RTTY"}, {14112., 14350., "SSB"},
    {18068., 18095., "CW"}, {18095., 18111., "RTTY"}, {18111., 18168., "SSB"},
    {21000., 21070., "CW"}, {21070., 21151., "RTTY"}, {21151., 21450., "SSB"},
    {24890., 24915., "CW"}, {24915., 24931., "RTTY"}, {24931., 24990., "SSB"},
    {28000., 28070., "CW"}, {28070., 28190., "RTTY"}, {28190., 28225., "CW"}, {28225., 29700., "SSB"},
    {50000., 50100., "CW"}, {50100., 50300., "SSB"},
    {70000., 70100., "CW"}, {70100., 70500., "SSB"},
    {144000., 144150., "CW"}, {144150., 144400., "SSB"},
    {432000., 432100., "CW"}, {432100., 432400., "SSB"},
    // QO-100 narrow-band transponder, downlink (AMSAT-DL band plan): CW, then
    // the digital segments (left to the comment and the working frequencies),
    // then SSB and mixed modes on either side of the middle beacon
    {10489500., 10489540., "CW"}, {10489650., 10489745., "SSB"}, {10489755., 10489990., "SSB"},
  };

  // On the QO-100 satellite: the 3cm downlink or the 13cm uplink
  bool onQO100 (double kHz)
  {
    return kHz > 0. && Radio::is_qo100 (Radio::Frequency (qRound64 (kHz * 1000.)));
  }
}

DXClusterWindow::DXClusterWindow (QSettings * settings
                                  , std::function<QString ()> node
                                  , std::function<QString ()> login
                                  , std::function<QString (qint64)> digimode
                                  , QWidget * parent)
  : QDialog {parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint}
  , settings_ {settings}
  , node_ {node}
  , login_ {login}
  , digimode_ {digimode}
{
  setWindowTitle (tr ("DX Cluster"));

  connectButton_ = new QPushButton {tr ("Connect"), this};
  auto clearButton = new QPushButton {tr ("Clear"), this};
  status_ = new QLabel {tr ("Not connected"), this};

  cbFT8_ = new QCheckBox {"FT8", this};
  cbFT4_ = new QCheckBox {"FT4", this};
  cbFT2_ = new QCheckBox {"FT2", this};
  cbCW_ = new QCheckBox {"CW", this};
  cbSSB_ = new QCheckBox {"SSB", this};
  cbRTTY_ = new QCheckBox {"RTTY", this};
  cbOther_ = new QCheckBox {tr ("Other"), this};
  cbOther_->setToolTip (tr ("Spots whose mode is not recognised, and other digital modes"));
  cbQO100_ = new QCheckBox {"QO-100", this};
  cbQO100_->setToolTip (tr ("Spots on the QO-100 satellite (10489.5 - 10490 MHz downlink or 2400 - 2400.5 MHz uplink), whatever their mode. The mode boxes do not apply to them."));

  table_ = new QTableWidget {0, ColCount, this};
  table_->setHorizontalHeaderLabels ({tr ("UTC"), tr ("Freq"), tr ("DX"), tr ("Mode"), tr ("Spotter"), tr ("Comment")});
  table_->verticalHeader ()->setVisible (false);
  table_->verticalHeader ()->setDefaultSectionSize (table_->fontMetrics ().height () + 6);
  table_->horizontalHeader ()->setStretchLastSection (true);
  table_->setEditTriggers (QAbstractItemView::NoEditTriggers);
  table_->setSelectionBehavior (QAbstractItemView::SelectRows);
  table_->setSelectionMode (QAbstractItemView::SingleSelection);
  table_->setToolTip (tr ("Click a spot to tune the rig to it. FT8 / FT4 / FT2 spots also switch the mode; on a CW, SSB or RTTY spot Enable Tx is switched off."));

  auto top = new QHBoxLayout;
  top->addWidget (connectButton_);
  top->addWidget (clearButton);
  top->addWidget (status_, 1);
  auto filters = new QHBoxLayout;
  filters->addWidget (new QLabel {tr ("Show:"), this});
  for (auto box : {cbFT8_, cbFT4_, cbFT2_, cbCW_, cbSSB_, cbRTTY_, cbOther_, cbQO100_})
    {
      box->setChecked (true);
      if (box == cbQO100_) filters->addSpacing (16);   // a band, not a mode: set apart
      filters->addWidget (box);
      connect (box, &QCheckBox::toggled, this, [this] {applyFilters ();});
    }
  filters->addStretch (1);
  auto layout = new QVBoxLayout {this};
  layout->addLayout (top);
  layout->addLayout (filters);
  layout->addWidget (table_, 1);
  resize (640, 420);

  loginTimer_ = new QTimer {this};
  loginTimer_->setSingleShot (true);
  reconnectTimer_ = new QTimer {this};
  reconnectTimer_->setSingleShot (true);

  connect (connectButton_, &QPushButton::clicked, this, [this] {
      if (wanted_) disconnectNow (); else connectNow ();
    });
  connect (clearButton, &QPushButton::clicked, this, [this] {table_->setRowCount (0);});
  connect (table_, &QTableWidget::cellClicked, this, [this] (int row, int) {
      auto freq = table_->item (row, ColFreq);
      auto call = table_->item (row, ColCall);
      auto mode = table_->item (row, ColMode);
      if (freq && call && mode)
        Q_EMIT spotClicked (call->text (), qRound64 (freq->text ().toDouble () * 1000.), mode->text ());
    });

  connect (&socket_, &QTcpSocket::connected, this, [this] {
      logged_ = false;
      buffer_.clear ();
      setStatus (tr ("Connected to %1, logging in...").arg (host_));
      loginTimer_->start (3000);  // log in even when no prompt is recognised
    });
  connect (&socket_, &QTcpSocket::readyRead, this, [this] {readData ();});
  connect (&socket_, &QTcpSocket::disconnected, this, [this] {
      loginTimer_->stop ();
      if (wanted_)
        {
          setStatus (tr ("Connection to %1 lost, next try in 30 s").arg (host_));
          reconnectTimer_->start (30000);
        }
      else setStatus (tr ("Not connected"));
    });
  connect (loginTimer_, &QTimer::timeout, this, [this] {
      if (logged_ || socket_.state () != QAbstractSocket::ConnectedState) return;
      logged_ = true;
      QString const login = login_ ();
      socket_.write ((login + "\r\n").toLatin1 ());
      setStatus (tr ("Connected to %1 as %2").arg (host_).arg (login));
      // the last spots, to start with a filled list
      QTimer::singleShot (2000, this, [this] {
          if (socket_.state () != QAbstractSocket::ConnectedState) return;
          historyUntil_ = QDateTime::currentDateTimeUtc ().addSecs (6);
          socket_.write ("sh/dx 30\r\n");
        });
    });
  connect (reconnectTimer_, &QTimer::timeout, this, [this] {
      if (wanted_ && socket_.state () == QAbstractSocket::UnconnectedState) connectNow ();
    });
  // a connection that could not be made at all gives no "disconnected"
  auto retry = new QTimer {this};
  connect (retry, &QTimer::timeout, this, [this] {
      if (wanted_ && socket_.state () == QAbstractSocket::UnconnectedState && !reconnectTimer_->isActive ())
        {
          setStatus (tr ("Can not connect to %1, next try in 30 s").arg (host_));
          reconnectTimer_->start (30000);
        }
    });
  retry->start (5000);
}

bool DXClusterWindow::isConnected () const
{
  return logged_ && socket_.state () == QAbstractSocket::ConnectedState;
}

bool DXClusterWindow::sendCommand (QString const& command)
{
  if (!isConnected ()) return false;
  socket_.write ((command + "\r\n").toLatin1 ());
  socket_.flush ();
  return true;
}

void DXClusterWindow::setStatus (QString const& text)
{
  status_->setText (text);
}

void DXClusterWindow::connectNow ()
{
  // node is "NAME host:port" or "host:port"
  QString const hostport = node_ ().simplified ().section (' ', -1);
  QString const host = hostport.section (':', 0, 0);
  quint16 port = hostport.section (':', 1, 1).toUShort ();
  if (!port) port = 7300;
  if (host.isEmpty () || login_ ().isEmpty ())
    {
      setStatus (tr ("Choose a DX cluster in the Reporting tab of the settings"));
      return;
    }
  host_ = hostport;
  wanted_ = true;
  connectButton_->setText (tr ("Disconnect"));
  setStatus (tr ("Connecting to %1...").arg (host_));
  socket_.abort ();
  socket_.connectToHost (host, port);
}

void DXClusterWindow::disconnectNow ()
{
  wanted_ = false;
  reconnectTimer_->stop ();
  loginTimer_->stop ();
  connectButton_->setText (tr ("Connect"));
  if (socket_.state () == QAbstractSocket::ConnectedState)
    {
      socket_.write ("bye\r\n");
      socket_.flush ();
      socket_.disconnectFromHost ();
    }
  else socket_.abort ();
  logged_ = false;
  setStatus (tr ("Not connected"));
}

void DXClusterWindow::readData ()
{
  QByteArray const in = socket_.readAll ();
  // telnet option negotiation (IAC cmd option) is of no use here: drop it
  for (int i = 0; i < in.size (); ++i)
    {
      unsigned char const c = static_cast<unsigned char> (in.at (i));
      if (c == 0xff) {i += 2; continue;}
      if (c == 0x07 || c == '\r') continue;
      buffer_.append (in.at (i));
    }
  if (!logged_)
    {
      // "login:", "Please enter your call:" ... - answer at once
      QString const seen = QString::fromLatin1 (buffer_).toLower ();
      if (seen.contains ("login") || seen.contains ("call")) loginTimer_->start (200);
    }
  int nl;
  while ((nl = buffer_.indexOf ('\n')) >= 0)
    {
      QString const line = QString::fromLatin1 (buffer_.left (nl));
      buffer_.remove (0, nl + 1);
      if (logged_) handleLine (line);
    }
  if (buffer_.size () > 4096) buffer_.clear ();   // a prompt with no line end
}

void DXClusterWindow::handleLine (QString const& line)
{
  // live spot:  DX de ON6DP:     14074.0  K1ABC        FT8 -12dB            1921Z JO20
  static QRegularExpression const live {R"(^DX de\s+(\S+?):?\s+(\d+\.\d+)\s+(\S+)\s*(.*?)\s*(\d{4})Z)"};
  // sh/dx:        14074.0  K1ABC       28-Nov-2026 1921Z  FT8 -12dB       <ON6DP>
  static QRegularExpression const hist {R"(^\s*(\d+\.\d+)\s+(\S+)\s+\d{1,2}-[A-Za-z]{3}-\d{4}\s+(\d{4})Z\s*(.*?)\s*<([^>]+)>\s*$)"};
  bool const history = historyUntil_.isValid () && QDateTime::currentDateTimeUtc () < historyUntil_;
  auto m = live.match (line);
  if (m.hasMatch ())
    {
      addSpot (m.captured (5), m.captured (2).toDouble (), m.captured (3), m.captured (1), m.captured (4), !history);
      return;
    }
  m = hist.match (line);
  if (m.hasMatch ())
    addSpot (m.captured (3), m.captured (1).toDouble (), m.captured (2), m.captured (5), m.captured (4), false);
}

QString DXClusterWindow::spotMode (double kHz, QString const& comment) const
{
  QString const c = comment.toUpper ();
  static QRegularExpression const ft8 {R"(\bFT-?8\b)"}, ft4 {R"(\bFT-?4\b)"}, ft2 {R"(\bFT-?2\b)"}
    , cw {R"(\bCW\b)"}, rtty {R"(\bRTTY\b)"}, ssb {R"(\b(SSB|USB|LSB|PHONE)\b)"}
    , other {R"(\b(PSK\d*|JT65|JT9|MSK144|FST4W?|Q65|WSPR|JS8|SSTV|JTTY|VARA|OLIVIA|MFSK|FM|AM)\b)"};
  if (c.contains (ft8)) return "FT8";
  if (c.contains (ft4)) return "FT4";
  if (c.contains (ft2)) return "FT2";
  if (c.contains (rtty)) return "RTTY";
  if (c.contains (other)) return "?";
  if (c.contains (cw)) return "CW";
  if (c.contains (ssb)) return "SSB";
  // a QO-100 spot may give the uplink: the working frequencies and the band
  // plan are those of the downlink
  if (onQO100 (kHz)) kHz = Radio::qo100_downlink (Radio::Frequency (qRound64 (kHz * 1000.))) / 1000.;
  QString const digi = digimode_ (qRound64 (kHz * 1000.));
  if (!digi.isEmpty ()) return digi;
  for (auto const& s : bandPlan) if (kHz >= s.from && kHz < s.to) return s.mode;
  return "?";
}

bool DXClusterWindow::modeShown (QString const& mode) const
{
  if (mode == "FT8") return cbFT8_->isChecked ();
  if (mode == "FT4") return cbFT4_->isChecked ();
  if (mode == "FT2") return cbFT2_->isChecked ();
  if (mode == "CW") return cbCW_->isChecked ();
  if (mode == "SSB") return cbSSB_->isChecked ();
  if (mode == "RTTY") return cbRTTY_->isChecked ();
  return cbOther_->isChecked ();
}

bool DXClusterWindow::rowShown (int row) const
{
  auto mode = table_->item (row, ColMode);
  if (!mode) return true;
  // a QO-100 spot follows its own box, whatever its mode
  if (mode->data (Qt::UserRole).toBool ()) return cbQO100_->isChecked ();
  return modeShown (mode->text ());
}

void DXClusterWindow::addSpot (QString const& utc, double kHz, QString const& call, QString const& spotter
                               , QString const& comment, bool atTop)
{
  if (kHz <= 0. || call.isEmpty ()) return;
  QString const mode = spotMode (kHz, comment);
  int const row = atTop ? 0 : table_->rowCount ();
  table_->insertRow (row);
  QString const hhmm = utc.size () == 4 ? utc.left (2) + ":" + utc.mid (2) : utc;
  QStringList const cells {hhmm, QString::number (kHz, 'f', 1), call.toUpper (), mode, spotter, comment};
  for (int col = 0; col < ColCount; ++col)
    {
      auto item = new QTableWidgetItem {cells.at (col)};
      if (col == ColFreq) item->setTextAlignment (Qt::AlignRight | Qt::AlignVCenter);
      if (col == ColCall) {auto f = item->font (); f.setBold (true); item->setFont (f);}
      // the cluster lays the comment out in columns (mode, report, state...): a
      // fixed-pitch font keeps them under one another
      if (col == cells.size () - 1) {auto f = QFontDatabase::systemFont (QFontDatabase::FixedFont); if (table_->font ().pointSizeF () > 0) f.setPointSizeF (table_->font ().pointSizeF ()); f.setBold (item->font ().bold ()); item->setFont (f);}
      if (col == ColMode) item->setData (Qt::UserRole, onQO100 (kHz));
      if (col == ColFreq && onQO100 (kHz)) item->setToolTip ("QO-100");
      table_->setItem (row, col, item);
    }
  table_->setRowHidden (row, !rowShown (row));
  while (table_->rowCount () > MaxSpots) table_->removeRow (table_->rowCount () - 1);
  if (table_->rowCount () <= 2) table_->resizeColumnsToContents ();
}

void DXClusterWindow::applyFilters ()
{
  for (int row = 0; row < table_->rowCount (); ++row) table_->setRowHidden (row, !rowShown (row));
}

void DXClusterWindow::saveState ()
{
  settings_->beginGroup ("DXClusterWindow");
  settings_->setValue ("Visible", isVisible ());
  settings_->setValue ("Geometry", saveGeometry ());
  settings_->setValue ("Connected", wanted_);
  settings_->setValue ("ShowFT8", cbFT8_->isChecked ());
  settings_->setValue ("ShowFT4", cbFT4_->isChecked ());
  settings_->setValue ("ShowFT2", cbFT2_->isChecked ());
  settings_->setValue ("ShowCW", cbCW_->isChecked ());
  settings_->setValue ("ShowSSB", cbSSB_->isChecked ());
  settings_->setValue ("ShowRTTY", cbRTTY_->isChecked ());
  settings_->setValue ("ShowOther", cbOther_->isChecked ());
  settings_->setValue ("ShowQO100", cbQO100_->isChecked ());
  settings_->endGroup ();
}

void DXClusterWindow::restoreState ()
{
  settings_->beginGroup ("DXClusterWindow");
  restoreGeometry (settings_->value ("Geometry").toByteArray ());
  cbFT8_->setChecked (settings_->value ("ShowFT8", true).toBool ());
  cbFT4_->setChecked (settings_->value ("ShowFT4", true).toBool ());
  cbFT2_->setChecked (settings_->value ("ShowFT2", true).toBool ());
  cbCW_->setChecked (settings_->value ("ShowCW", true).toBool ());
  cbSSB_->setChecked (settings_->value ("ShowSSB", true).toBool ());
  cbRTTY_->setChecked (settings_->value ("ShowRTTY", true).toBool ());
  cbOther_->setChecked (settings_->value ("ShowOther", true).toBool ());
  cbQO100_->setChecked (settings_->value ("ShowQO100", true).toBool ());
  bool const visible = settings_->value ("Visible", false).toBool ();
  bool const connected = settings_->value ("Connected", false).toBool ();
  settings_->endGroup ();
  if (visible) show ();
  if (connected) connectNow ();
}
