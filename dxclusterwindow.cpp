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
#include <QLineEdit>
#include <QScrollBar>
#include <QColor>
#include <QBrush>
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
  // rounded "pill" buttons as in SWISSLOG Web, on the dark grey of JTDX-ON:
  // blue when chosen, green for "All" / QO-100 when on
  setStyleSheet (
      "QPushButton[pill=\"true\"] {border: 1px solid #7a8794; border-radius: 9px; padding: 1px 8px; font-weight: bold; background: #3a4048; color: #e8ecf0;}"
      "QPushButton[pill=\"true\"]:checked {background: #1f6fd6; border-color: #1f6fd6; color: white;}"
      "QPushButton[variant=\"green\"]:checked {background: #1f9d48; border-color: #1f9d48; color: white;}"
      "QLineEdit {border: 1px solid #7a8794; border-radius: 7px; padding: 1px 5px;}"
      "QLabel[legend=\"true\"] {border: 1px solid #7a8794; border-radius: 6px; padding: 0px 6px; color: white; font-weight: bold;}");
  auto pill = [this] (QString const& text, QString const& cls = "pill") {
      auto b = new QPushButton {text, this};
      b->setCheckable (true);
      b->setProperty ("pill", true);
      if (cls != "pill") b->setProperty ("variant", "green");   // "All" buttons and QO-100
      b->setFocusPolicy (Qt::NoFocus);
      b->setCursor (Qt::PointingHandCursor);
      return b;
    };
  auto bold = [this] (QString const& text) {auto l = new QLabel {"<b>" + text + "</b>", this}; return l;};

  // ---- row 1: connection, list of clusters, pause, QO-100, status
  connectButton_ = new QPushButton {tr ("Connect"), this};
  auto clearButton = new QPushButton {tr ("Clear"), this};
  pauseButton_ = new QPushButton {QString::fromUtf8 ("\u275a\u275a"), this};
  pauseButton_->setCheckable (true);
  pauseButton_->setToolTip (tr ("Pause / resume the list (the spots received meanwhile are added on resume)"));
  qoButton_ = pill (QString::fromUtf8 ("\U0001F6F0 QO-100"), "qo");
  qoButton_->setToolTip (tr ("Only the spots on the QO-100 satellite (10489.5 - 10490 MHz downlink or 2400 - 2400.5 MHz uplink), whatever their mode. Click again for all the spots."));
  status_ = new QLabel {tr ("Not connected"), this};
  status_->setTextInteractionFlags (Qt::TextSelectableByMouse);

  // ---- rows 2 and 3: modes, bands
  allModes_ = pill (tr ("All"), "all");
  for (auto const& m : {"FT8", "FT4", "FT2", "SSB", "CW", "RTTY", "JTTY"}) modeButtons_ << pill (m);
  modeButtons_ << pill (tr ("Other"));
  modeButtons_.last ()->setProperty ("key", "*");
  modeButtons_.last ()->setToolTip (tr ("Spots whose mode is not recognised, and other digital modes"));
  allBands_ = pill (tr ("All bands"), "all");
  for (auto const& b : {"160m", "80m", "60m", "40m", "30m", "20m", "17m", "15m", "12m", "10m", "6m", "4m", "2m", "70cm", "13cm"})
    {
      auto btn = pill (QString {b}.endsWith ("cm") ? QString {b} : QString {b}.chopped (1));
      btn->setProperty ("key", b);
      btn->setToolTip (b);
      bandButtons_ << btn;
    }
  count_ = new QLabel {this};

  // ---- row 4: DXCC, continents, CQ zone
  dxcc_ = new QLineEdit {this};
  dxcc_->setPlaceholderText ("DL, F, !ON...");
  dxcc_->setToolTip (tr ("Prefixes of the DX station or names of countries, separated by commas; ! in front = exclude"));
  dxcc_->setMaximumWidth (150);
  for (auto const& c : {"AF", "AN", "AS", "EU", "NA", "OC", "SA"}) contButtons_ << pill (c);
  zone_ = new QLineEdit {this};
  zone_->setPlaceholderText ("14, 15-16");
  zone_->setToolTip (tr ("CQ zones of the DX station: numbers and ranges separated by commas"));
  zone_->setMaximumWidth (90);
  auto clearGeo = new QPushButton {QString::fromUtf8 ("\u2715"), this};
  clearGeo->setToolTip (tr ("Clear DXCC, continents and CQ zone"));
  clearGeo->setFixedWidth (30);

  // ---- row 5: options and legend
  newTop_ = new QCheckBox {tr ("Newest on top"), this};
  newTop_->setChecked (true);
  colours_ = new QCheckBox {tr ("Colours"), this};
  colours_->setChecked (true);
  auto legend = [this] (QString const& text, QString const& colour) {
      auto l = new QLabel {text, this};
      l->setProperty ("legend", true);
      l->setStyleSheet ("background: " + colour + ";");
      return l;
    };
  auto clearAll = new QPushButton {QString::fromUtf8 ("\u2715 ") + tr ("All filters"), this};
  clearAll->setToolTip (tr ("Remove every filter: modes, bands, DXCC, continents, CQ zone, column filters and QO-100"));

  // ---- the list, with a filter box above each column
  table_ = new QTableWidget {0, ColCount, this};
  table_->setHorizontalHeaderLabels ({"GMT", tr ("DX de"), tr ("Freq"), tr ("DX station"), tr ("Mode"), tr ("Comments"), "LoTW", tr ("Country")});
  table_->verticalHeader ()->setVisible (false);
  table_->verticalHeader ()->setDefaultSectionSize (table_->fontMetrics ().height () + 6);
  table_->horizontalHeader ()->setStretchLastSection (true);
  table_->setEditTriggers (QAbstractItemView::NoEditTriggers);
  table_->setSelectionBehavior (QAbstractItemView::SelectRows);
  table_->setSelectionMode (QAbstractItemView::SingleSelection);
  table_->setToolTip (tr ("Click a spot to tune the rig to it. FT8 / FT4 / FT2 spots also switch the mode; on a CW, SSB or RTTY spot Enable Tx is switched off."));
  {
    int const widths[][2] = {{ColTime, 52}, {ColSpotter, 90}, {ColFreq, 86}, {ColCall, 96}, {ColMode, 50}, {ColComment, 260}, {ColLotw, 40}};
    for (auto const& w : widths) table_->setColumnWidth (w[0], w[1]);
  }
  filterBar_ = new QWidget {this};
  filterBar_->setFixedHeight (table_->fontMetrics ().height () + 10);
  for (int c = 0; c < ColCount; ++c)
    {
      auto e = new QLineEdit {filterBar_};
      e->setToolTip (tr ("Column filter: wildcards * and ?, several patterns separated by commas, ! in front = exclude. Empty = no filter."));
      e->setClearButtonEnabled (false);
      colFilters_ << e;
      connect (e, &QLineEdit::textChanged, this, [this] {render ();});
    }
  connect (table_->horizontalHeader (), &QHeaderView::sectionResized, this, [this] {placeFilters ();});
  connect (table_->horizontalScrollBar (), &QScrollBar::valueChanged, this, [this] {placeFilters ();});

  // ---- layout
  auto row1 = new QHBoxLayout;
  row1->addWidget (connectButton_);
  row1->addWidget (clearButton);
  row1->addWidget (pauseButton_);
  row1->addWidget (qoButton_);
  row1->addWidget (status_, 1);
  auto row2 = new QHBoxLayout;
  row2->setSpacing (3);
  row2->addWidget (bold (tr ("Modes:")));
  row2->addWidget (allModes_);
  for (auto b : modeButtons_) row2->addWidget (b);
  row2->addStretch (1);
  auto row3 = new QHBoxLayout;
  row3->setSpacing (3);
  row3->addWidget (bold (tr ("Bands:")));
  row3->addWidget (allBands_);
  for (auto b : bandButtons_) row3->addWidget (b);
  row3->addSpacing (6);
  row3->addWidget (count_);
  row3->addStretch (1);
  auto row4 = new QHBoxLayout;
  row4->setSpacing (3);
  row4->addWidget (bold ("DXCC:"));
  row4->addWidget (dxcc_);
  row4->addSpacing (8);
  row4->addWidget (bold (tr ("Continents:")));
  for (auto b : contButtons_) row4->addWidget (b);
  row4->addSpacing (8);
  row4->addWidget (bold (tr ("CQ zone:")));
  row4->addWidget (zone_);
  row4->addWidget (clearGeo);
  row4->addStretch (1);
  auto row5 = new QHBoxLayout;
  row5->setSpacing (6);
  row5->addWidget (bold (tr ("Options:")));
  row5->addWidget (newTop_);
  row5->addWidget (colours_);
  row5->addWidget (legend (tr ("New DXCC"), "#8b2a35"));
  row5->addWidget (legend (tr ("New band"), "#8a5414"));
  row5->addWidget (legend (tr ("New mode"), "#24507e"));
  row5->addWidget (clearAll);
  row5->addStretch (1);
  auto layout = new QVBoxLayout {this};
  layout->setSpacing (4);
  for (auto r : {row1, row2, row3, row4, row5}) layout->addLayout (r);
  layout->addWidget (filterBar_);
  layout->addWidget (table_, 1);
  auto foot = new QLabel {tr ("<b>L</b> = LoTW user. A click on a spot tunes the rig."), this};
  layout->addWidget (foot);
  resize (900, 560);

  // ---- behaviour of the buttons
  auto keyOf = [] (QPushButton * b) {return b->property ("key").isValid () ? b->property ("key").toString () : b->text ();};
  for (auto b : modeButtons_)
    connect (b, &QPushButton::clicked, this, [this, b, keyOf] (bool on) {if (on) modes_ << keyOf (b); else modes_.remove (keyOf (b)); drawButtons (); render ();});
  for (auto b : bandButtons_)
    connect (b, &QPushButton::clicked, this, [this, b, keyOf] (bool on) {
        if (on) {bands_ << keyOf (b); if (keyOf (b) != "13cm") qoButton_->setChecked (false);} else bands_.remove (keyOf (b));
        drawButtons (); render ();});
  for (auto b : contButtons_)
    connect (b, &QPushButton::clicked, this, [this, b] (bool on) {if (on) conts_ << b->text (); else conts_.remove (b->text ()); render ();});
  connect (allModes_, &QPushButton::clicked, this, [this] {modes_.clear (); drawButtons (); render ();});
  connect (allBands_, &QPushButton::clicked, this, [this] {bands_.clear (); drawButtons (); render ();});
  connect (qoButton_, &QPushButton::clicked, this, [this] {render ();});
  connect (dxcc_, &QLineEdit::textChanged, this, [this] {render ();});
  connect (zone_, &QLineEdit::textChanged, this, [this] {render ();});
  connect (clearGeo, &QPushButton::clicked, this, [this] {
      dxcc_->clear (); zone_->clear (); conts_.clear ();
      for (auto b : contButtons_) b->setChecked (false);
      render ();});
  connect (clearAll, &QPushButton::clicked, this, [this] {
      modes_.clear (); bands_.clear (); conts_.clear ();
      for (auto b : contButtons_) b->setChecked (false);
      qoButton_->setChecked (false);
      dxcc_->blockSignals (true); zone_->blockSignals (true); dxcc_->clear (); zone_->clear (); dxcc_->blockSignals (false); zone_->blockSignals (false);
      for (auto e : colFilters_) {e->blockSignals (true); e->clear (); e->blockSignals (false);}
      drawButtons (); render ();});
  connect (newTop_, &QCheckBox::toggled, this, [this] {render ();});
  connect (colours_, &QCheckBox::toggled, this, [this] {render ();});
  connect (pauseButton_, &QPushButton::toggled, this, [this] (bool on) {
      paused_ = on;
      if (!on)
        {
          for (int i = queue_.size () - 1; i >= 0; --i) spots_.prepend (queue_.at (i));
          queue_.clear ();
          while (spots_.size () > MaxSpots) spots_.removeLast ();
          render ();
        }
    });
  drawButtons ();

  loginTimer_ = new QTimer {this};
  loginTimer_->setSingleShot (true);
  reconnectTimer_ = new QTimer {this};
  reconnectTimer_->setSingleShot (true);

  connect (connectButton_, &QPushButton::clicked, this, [this] {
      if (wanted_) disconnectNow (); else connectNow ();
    });
  connect (clearButton, &QPushButton::clicked, this, [this] {spots_.clear (); queue_.clear (); render ();});
  connect (table_, &QTableWidget::cellClicked, this, [this] (int row, int) {
      auto freq = table_->item (row, ColFreq);
      auto call = table_->item (row, ColCall);
      auto mode = table_->item (row, ColMode);
      if (freq && call && mode)
        Q_EMIT spotClicked (call->text (), qRound64 (freq->data (Qt::UserRole).toDouble () * 1000.), mode->text ());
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
      addSpot (m.captured (5), m.captured (2).toDouble (), m.captured (3), m.captured (1), m.captured (4), history);
      return;
    }
  m = hist.match (line);
  if (m.hasMatch ())
    addSpot (m.captured (3), m.captured (1).toDouble (), m.captured (2), m.captured (5), m.captured (4), true);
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

QString DXClusterWindow::bandOf (double kHz, bool qo100)
{
  if (qo100) return "13cm";   // QO-100: uplink band, as in SWISSLOG Web
  struct B {double from; double to; char const * name;};
  static B const bands[] = {{1800., 2000., "160m"}, {3500., 4000., "80m"}, {5250., 5450., "60m"}, {7000., 7300., "40m"}, {10100., 10150., "30m"}
    , {14000., 14350., "20m"}, {18068., 18168., "17m"}, {21000., 21450., "15m"}, {24890., 24990., "12m"}, {28000., 29700., "10m"}
    , {50000., 54000., "6m"}, {70000., 71000., "4m"}, {144000., 148000., "2m"}, {430000., 440000., "70cm"}, {2300000., 2450000., "13cm"}};
  for (auto const& b : bands) if (kHz >= b.from && kHz <= b.to) return b.name;
  return QString {};
}

namespace
{
  // one pattern: * and ? wildcards, otherwise "contains"... as in SWISSLOG Web
  // the pattern matches the whole text when it has a wildcard, else the start
  bool wildOne (QString const& pattern, QString const& text)
  {
    if (pattern.isEmpty ()) return true;
    if (pattern.contains ('*') || pattern.contains ('?'))
      {
        QString rx = QRegularExpression::escape (pattern);
        rx.replace ("\\*", ".*").replace ("\\?", ".");
        return QRegularExpression {"^" + rx + "$", QRegularExpression::CaseInsensitiveOption}.match (text).hasMatch ();
      }
    return text.startsWith (pattern, Qt::CaseInsensitive);
  }
  // "DL*, F*, !ON*": one of the positive patterns (if any) and none of the "!" ones
  bool wildList (QString const& filter, QString const& text)
  {
    QStringList pos, neg;
    for (auto p : filter.split (',', Qt::SkipEmptyParts))
      {
        p = p.trimmed ();
        if (p.startsWith ('!')) {if (p.size () > 1) neg << p.mid (1);} else if (!p.isEmpty ()) pos << p;
      }
    for (auto const& n : neg) if (wildOne (n, text)) return false;
    if (pos.isEmpty ()) return true;
    for (auto const& p : pos) if (wildOne (p, text)) return true;
    return false;
  }
  // "14, 15-16"
  bool zoneOk (QString const& filter, int zone)
  {
    bool any = false;
    for (auto p : filter.split (',', Qt::SkipEmptyParts))
      {
        p = p.trimmed ();
        bool ok1, ok2;
        if (p.contains ('-'))
          {
            int const a = p.section ('-', 0, 0).trimmed ().toInt (&ok1), b = p.section ('-', 1, 1).trimmed ().toInt (&ok2);
            if (!ok1 || !ok2) continue;
            any = true;
            if (zone >= a && zone <= b) return true;
          }
        else
          {
            int const a = p.toInt (&ok1);
            if (!ok1) continue;
            any = true;
            if (zone == a) return true;
          }
      }
    return !any;
  }
}

bool DXClusterWindow::shown (Spot const& s) const
{
  if (qoButton_->isChecked () && !s.qo100) return false;
  if (!qoButton_->isChecked ())
    {
      if (!modes_.isEmpty ())
        {
          static QStringList const known {"FT8", "FT4", "FT2", "SSB", "CW", "RTTY", "JTTY"};
          if (!modes_.contains (known.contains (s.mode) ? s.mode : QString {"*"})) return false;
        }
      if (!bands_.isEmpty () && !bands_.contains (s.band)) return false;
    }
  if (!conts_.isEmpty () && !conts_.contains (s.cont)) return false;
  if (!zone_->text ().trimmed ().isEmpty () && (!s.cqz || !zoneOk (zone_->text (), s.cqz))) return false;
  if (!dxcc_->text ().trimmed ().isEmpty ())
    {
      // a prefix of the call, or the start of the country name
      bool const call = wildList (dxcc_->text (), s.call);
      bool country = false;
      QStringList pos;
      for (auto p : dxcc_->text ().split (',', Qt::SkipEmptyParts)) if (!p.trimmed ().startsWith ('!') && p.trimmed ().size () > 2) pos << p.trimmed ();
      for (auto const& p : pos) if (s.country.startsWith (p, Qt::CaseInsensitive)) country = true;
      if (!call && !country) return false;
    }
  QStringList const cells {s.utc, s.spotter, QString::number (s.kHz, 'f', 1), s.call, s.mode, s.comment, s.lotw ? "L" : "", s.country};
  for (int c = 0; c < ColCount && c < colFilters_.size (); ++c)
    if (!colFilters_.at (c)->text ().trimmed ().isEmpty () && !wildList (colFilters_.at (c)->text (), cells.at (c))) return false;
  return true;
}

void DXClusterWindow::insertRow (int row, Spot const& s, int index)
{
  table_->insertRow (row);
  QStringList const cells {s.utc, s.spotter, QString::number (s.kHz, 'f', 1), s.call, s.mode, s.comment, s.lotw ? "L" : "", s.country};
  QColor const tint = !colours_->isChecked () ? QColor {} : s.status == 1 ? QColor {"#8b2a35"} : s.status == 2 ? QColor {"#8a5414"} : s.status == 3 ? QColor {"#24507e"} : QColor {};
  for (int col = 0; col < ColCount; ++col)
    {
      auto item = new QTableWidgetItem {cells.at (col)};
      if (col == ColFreq) {item->setTextAlignment (Qt::AlignRight | Qt::AlignVCenter); item->setData (Qt::UserRole, s.kHz); if (s.qo100) item->setToolTip ("QO-100");}
      if (col == ColTime || col == ColCall) {auto f = item->font (); f.setBold (true); item->setFont (f);}
      if (col == ColTime) item->setTextAlignment (Qt::AlignCenter);
      if (col == ColLotw)
        {
          item->setTextAlignment (Qt::AlignCenter);
          if (s.lotw) {auto f = item->font (); f.setBold (true); item->setFont (f); item->setBackground (QColor {"#7a1f1f"}); item->setForeground (Qt::white); item->setToolTip (tr ("LoTW user"));}
        }
      // the cluster lays the comment out in columns (mode, report, state...): a
      // fixed-pitch font keeps them under one another
      if (col == ColComment) {auto f = QFontDatabase::systemFont (QFontDatabase::FixedFont); if (table_->font ().pointSizeF () > 0) f.setPointSizeF (table_->font ().pointSizeF ()); item->setFont (f);}
      if (col == ColCall && s.status)
        item->setToolTip (s.status == 1 ? tr ("New DXCC") : s.status == 2 ? tr ("New band for this DXCC") : tr ("New mode on this band for this DXCC"));
      if (tint.isValid () && col != ColLotw) {item->setBackground (tint); item->setForeground (Qt::white);}
      if (col == ColCall) item->setData (Qt::UserRole, index);
      table_->setItem (row, col, item);
    }
}

void DXClusterWindow::render ()
{
  table_->setUpdatesEnabled (false);
  table_->setRowCount (0);
  bool const top = newTop_->isChecked ();
  for (int i = 0; i < spots_.size (); ++i)
    if (shown (spots_.at (i))) insertRow (top ? table_->rowCount () : 0, spots_.at (i), i);
  table_->setUpdatesEnabled (true);
  if (!top) table_->scrollToBottom (); else table_->scrollToTop ();
  updateCount ();
  placeFilters ();
}

void DXClusterWindow::updateCount ()
{
  count_->setText (tr ("%1 / %2 spots").arg (table_->rowCount ()).arg (spots_.size ()));
}

void DXClusterWindow::placeFilters ()
{
  auto header = table_->horizontalHeader ();
  int const x0 = table_->frameWidth () + table_->x () - filterBar_->x ();
  for (int c = 0; c < colFilters_.size (); ++c)
    {
      auto e = colFilters_.at (c);
      int const w = header->sectionSize (c);
      if (header->isSectionHidden (c) || w < 12) {e->hide (); continue;}
      e->setGeometry (x0 + header->sectionViewportPosition (c) + 1, 2, w - 2, filterBar_->height () - 4);
      e->show ();
    }
}

void DXClusterWindow::drawButtons ()
{
  auto keyOf = [] (QPushButton * b) {return b->property ("key").isValid () ? b->property ("key").toString () : b->text ();};
  for (auto b : modeButtons_) b->setChecked (modes_.contains (keyOf (b)));
  for (auto b : bandButtons_) b->setChecked (bands_.contains (keyOf (b)));
  allModes_->setChecked (modes_.isEmpty ());
  allBands_->setChecked (bands_.isEmpty ());
}

void DXClusterWindow::addSpot (QString const& utc, double kHz, QString const& call, QString const& spotter
                               , QString const& comment, bool history)
{
  if (kHz <= 0. || call.isEmpty ()) return;
  Spot s;
  s.utc = utc.size () == 4 ? utc.left (2) + ":" + utc.mid (2) : utc;
  s.kHz = kHz;
  s.call = call.toUpper ();
  s.spotter = spotter;
  s.comment = comment;
  s.mode = spotMode (kHz, comment);
  s.qo100 = onQO100 (kHz);
  s.band = bandOf (kHz, s.qo100);
  if (info_)
    {
      SpotInfo const i = info_ (s.call, qRound64 (kHz * 1000.), s.mode == "?" ? QString {} : s.mode);
      // "EU,Belgium,14,27"
      QStringList const parts = i.country.split (',');
      if (parts.size () >= 3 && !parts.at (1).startsWith ("where"))
        {
          s.cont = parts.at (0).trimmed ();
          s.country = parts.at (1).trimmed ();
          s.cqz = parts.at (2).trimmed ().toInt ();
        }
      s.status = i.status;
      s.lotw = i.lotw;
    }
  // the answers to sh/dx (history) are older than the live spots already listed
  if (paused_ && !history) {queue_.prepend (s); return;}
  if (history)
    {
      spots_.append (s);
      while (spots_.size () > MaxSpots) spots_.removeLast ();
      render ();
      return;
    }
  spots_.prepend (s);
  bool const top = newTop_->isChecked ();
  // the oldest spot goes when the list is full: its row too, if it is shown
  while (spots_.size () > MaxSpots)
    {
      Spot const old = spots_.takeLast ();
      if (shown (old) && table_->rowCount ()) table_->removeRow (top ? table_->rowCount () - 1 : 0);
    }
  // a live spot is added without redrawing the whole list
  if (shown (s))
    {
      bool const atEnd = table_->verticalScrollBar ()->value () >= table_->verticalScrollBar ()->maximum () - 2;
      insertRow (top ? 0 : table_->rowCount (), s, 0);
      if (!top && atEnd) table_->scrollToBottom ();
    }
  updateCount ();
}

void DXClusterWindow::saveState ()
{
  settings_->beginGroup ("DXClusterWindow");
  settings_->setValue ("Visible", isVisible ());
  settings_->setValue ("Geometry", saveGeometry ());
  settings_->setValue ("Connected", wanted_);
  settings_->setValue ("Modes", QStringList {modes_.begin (), modes_.end ()});
  settings_->setValue ("Bands", QStringList {bands_.begin (), bands_.end ()});
  settings_->setValue ("Continents", QStringList {conts_.begin (), conts_.end ()});
  settings_->setValue ("DXCC", dxcc_->text ());
  settings_->setValue ("CQZone", zone_->text ());
  settings_->setValue ("QO100Only", qoButton_->isChecked ());
  settings_->setValue ("NewestOnTop", newTop_->isChecked ());
  settings_->setValue ("Colours", colours_->isChecked ());
  QStringList cf;
  for (auto e : colFilters_) cf << e->text ();
  settings_->setValue ("ColumnFilters", cf);
  settings_->setValue ("Header", table_->horizontalHeader ()->saveState ());
  settings_->endGroup ();
}

void DXClusterWindow::restoreState ()
{
  settings_->beginGroup ("DXClusterWindow");
  restoreGeometry (settings_->value ("Geometry").toByteArray ());
  auto toSet = [] (QStringList const& l) {return QSet<QString> {l.begin (), l.end ()};};
  modes_ = toSet (settings_->value ("Modes").toStringList ());
  bands_ = toSet (settings_->value ("Bands").toStringList ());
  conts_ = toSet (settings_->value ("Continents").toStringList ());
  for (auto b : contButtons_) b->setChecked (conts_.contains (b->text ()));
  dxcc_->blockSignals (true); zone_->blockSignals (true);
  dxcc_->setText (settings_->value ("DXCC").toString ());
  zone_->setText (settings_->value ("CQZone").toString ());
  dxcc_->blockSignals (false); zone_->blockSignals (false);
  qoButton_->setChecked (settings_->value ("QO100Only", false).toBool ());
  newTop_->blockSignals (true); colours_->blockSignals (true);
  newTop_->setChecked (settings_->value ("NewestOnTop", true).toBool ());
  colours_->setChecked (settings_->value ("Colours", true).toBool ());
  newTop_->blockSignals (false); colours_->blockSignals (false);
  QStringList const cf = settings_->value ("ColumnFilters").toStringList ();
  for (int c = 0; c < colFilters_.size () && c < cf.size (); ++c) {colFilters_.at (c)->blockSignals (true); colFilters_.at (c)->setText (cf.at (c)); colFilters_.at (c)->blockSignals (false);}
  QByteArray const header = settings_->value ("Header").toByteArray ();
  if (!header.isEmpty ()) table_->horizontalHeader ()->restoreState (header);
  bool const visible = settings_->value ("Visible", false).toBool ();
  bool const connected = settings_->value ("Connected", false).toBool ();
  settings_->endGroup ();
  drawButtons ();
  render ();
  if (visible) show ();
  if (connected) connectNow ();
}

void DXClusterWindow::showEvent (QShowEvent * e)
{
  QDialog::showEvent (e);
  QTimer::singleShot (0, this, [this] {placeFilters ();});
}

void DXClusterWindow::resizeEvent (QResizeEvent * e)
{
  QDialog::resizeEvent (e);
  placeFilters ();
}
