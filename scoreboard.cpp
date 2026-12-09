// ON6DP: live contest score, posted to an online scoreboard.
// See scoreboard.h.

#include "scoreboard.h"

#include <cmath>
#include <algorithm>

#include <QSettings>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QTimer>
#include <QXmlStreamWriter>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QSaveFile>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QSet>
#include <QMap>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QDateTimeEdit>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QCoreApplication>

namespace
{
  char const * const log_file_name = "contest_score.json";
  char const * const default_url = "https://contestonlinescore.com/post/";
  char const * const date_format = "yyyy-MM-dd HH:mm";
  double const pi = 3.14159265358979323846;

  QString log_path ()
  {
    return QDir {QStandardPaths::writableLocation (QStandardPaths::DataLocation)}.absoluteFilePath (log_file_name);
  }

  // centre of a 4-character locator (a 6-character one is cut to 4, as
  // the WW Digi rules measure between grid square centres)
  bool grid_centre (QString const& grid, double * lat, double * lon)
  {
    auto const g = grid.trimmed ().toUpper ();
    if (g.size () < 4) return false;
    int const a = g.at (0).unicode () - 'A';
    int const b = g.at (1).unicode () - 'A';
    int const c = g.at (2).unicode () - '0';
    int const d = g.at (3).unicode () - '0';
    if (a < 0 || a > 17 || b < 0 || b > 17 || c < 0 || c > 9 || d < 0 || d > 9) return false;
    *lon = -180. + 20. * a + 2. * c + 1.;
    *lat = -90. + 10. * b + 1. * d + .5;
    return true;
  }

  // great circle distance in km, -1 when a locator is not usable
  double grid_distance (QString const& from, QString const& to)
  {
    double lat1, lon1, lat2, lon2;
    if (!grid_centre (from, &lat1, &lon1) || !grid_centre (to, &lat2, &lon2)) return -1.;
    double const rad = pi / 180.;
    double const dlat = (lat2 - lat1) * rad;
    double const dlon = (lon2 - lon1) * rad;
    double const h = std::sin (dlat / 2.) * std::sin (dlat / 2.)
      + std::cos (lat1 * rad) * std::cos (lat2 * rad) * std::sin (dlon / 2.) * std::sin (dlon / 2.);
    return 2. * 6371. * std::asin (std::sqrt (qMin (1., h)));
  }

  // "20m" -> "20", as the scoreboards name bands in the breakdown
  QString board_band (QString const& band)
  {
    auto b = band.trimmed ().toUpper ();
    if (b.endsWith ("CM")) return band.trimmed ().toLower ();
    if (b.endsWith ('M')) b.chop (1);
    return b;
  }

  // metres, for sorting the breakdown from 160 m down
  double band_metres (QString const& band)
  {
    auto b = band.trimmed ().toUpper ();
    if (b.endsWith ("CM")) {b.chop (2); return b.toDouble () / 100.;}
    if (b.endsWith ('M')) b.chop (1);
    return b.toDouble ();
  }

  QDateTime utc (QDateTime t)
  {
    t.setTimeSpec (Qt::UTC);
    return t;
  }
}

ScoreBoard::ScoreBoard (QSettings * settings, QObject * parent)
  : QObject {parent}
  , settings_ {settings}
    // own manager, as Club Log: others read every reply of the shared one
  , network_manager_ {new QNetworkAccessManager {this}}
  , timer_ {new QTimer {this}}
{
  read_settings ();
  load_log ();
  connect (timer_, &QTimer::timeout, this, [this] {post (false);});
  arm_timer ();
}

void ScoreBoard::read_settings ()
{
  settings_->beginGroup ("ScoreBoard");
  enabled_ = settings_->value ("Enabled", false).toBool ();
  url_ = settings_->value ("URL", default_url).toString ();
  user_ = settings_->value ("User").toString ();
  password_ = settings_->value ("Password").toString ();
  interval_min_ = qBound (1, settings_->value ("IntervalMinutes", 2).toInt (), 30);
  contest_id_ = settings_->value ("ContestId", "WW-DIGI").toString ();
  rules_ = settings_->value ("Rules", int (WWDigi)).toInt ();
  points_per_qso_ = qBound (1, settings_->value ("PointsPerQSO", 1).toInt (), 100);
  mult_type_ = settings_->value ("MultType", int (Country)).toInt ();
  mult_per_band_ = settings_->value ("MultPerBand", true).toBool ();
  dupe_per_mode_ = settings_->value ("DupePerMode", false).toBool ();
  start_ = utc (settings_->value ("Start").toDateTime ());
  end_ = utc (settings_->value ("End").toDateTime ());
  my_call_ = settings_->value ("MyCall").toString ();
  my_grid_ = settings_->value ("MyGrid").toString ();
  power_ = settings_->value ("Power", "LOW").toString ();
  assisted_ = settings_->value ("Assisted", true).toBool ();
  club_ = settings_->value ("Club").toString ();
  settings_->endGroup ();
}

void ScoreBoard::write_settings () const
{
  settings_->beginGroup ("ScoreBoard");
  settings_->setValue ("Enabled", enabled_);
  settings_->setValue ("URL", url_);
  settings_->setValue ("User", user_);
  settings_->setValue ("Password", password_);
  settings_->setValue ("IntervalMinutes", interval_min_);
  settings_->setValue ("ContestId", contest_id_);
  settings_->setValue ("Rules", rules_);
  settings_->setValue ("PointsPerQSO", points_per_qso_);
  settings_->setValue ("MultType", mult_type_);
  settings_->setValue ("MultPerBand", mult_per_band_);
  settings_->setValue ("DupePerMode", dupe_per_mode_);
  settings_->setValue ("Start", start_);
  settings_->setValue ("End", end_);
  settings_->setValue ("MyCall", my_call_);
  settings_->setValue ("MyGrid", my_grid_);
  settings_->setValue ("Power", power_);
  settings_->setValue ("Assisted", assisted_);
  settings_->setValue ("Club", club_);
  settings_->endGroup ();
}

void ScoreBoard::load_log ()
{
  log_.clear ();
  QFile file {log_path ()};
  if (!file.open (QIODevice::ReadOnly)) return;
  auto const array = QJsonDocument::fromJson (file.readAll ()).array ();
  for (auto const& value : array) {
    auto const o = value.toObject ();
    QSO qso;
    qso.call = o.value ("call").toString ();
    qso.grid = o.value ("grid").toString ();
    qso.band = o.value ("band").toString ();
    qso.mode = o.value ("mode").toString ();
    qso.country = o.value ("country").toString ();
    qso.time = QDateTime::fromSecsSinceEpoch (qint64 (o.value ("time").toDouble ()), Qt::UTC);
    if (!qso.call.isEmpty ()) log_.append (qso);
  }
}

void ScoreBoard::save_log () const
{
  QJsonArray array;
  for (auto const& qso : log_) {
    QJsonObject o;
    o.insert ("call", qso.call);
    o.insert ("grid", qso.grid);
    o.insert ("band", qso.band);
    o.insert ("mode", qso.mode);
    o.insert ("country", qso.country);
    o.insert ("time", double (qso.time.toSecsSinceEpoch ()));
    array.append (o);
  }
  QDir {}.mkpath (QStandardPaths::writableLocation (QStandardPaths::DataLocation));
  QSaveFile file {log_path ()};
  if (!file.open (QIODevice::WriteOnly)) return;
  file.write (QJsonDocument {array}.toJson (QJsonDocument::Compact));
  file.commit ();
}

bool ScoreBoard::in_period (QDateTime const& t) const
{
  if (!start_.isValid () || !end_.isValid ()) return false;
  return t >= start_ && t <= end_;
}

void ScoreBoard::add_qso (QString const& call, QString const& grid, QString const& band, QString const& mode
                          , QDateTime const& time_on, QString const& country, QString const& my_grid)
{
  if (!enabled_) return;
  auto const t = time_on.toUTC ();
  if (!in_period (t)) return;
  if (!my_grid.trimmed ().isEmpty ()) my_grid_ = my_grid.trimmed ().toUpper ();
  QSO qso;
  qso.call = call.trimmed ().toUpper ();
  qso.grid = grid.trimmed ().toUpper ().left (4);
  qso.band = band.trimmed ().toLower ();
  qso.mode = mode.trimmed ().toUpper ();
  qso.country = country.trimmed ();
  qso.time = t;
  if (qso.call.isEmpty ()) return;
  log_.append (qso);
  save_log ();
  Q_EMIT status_message (summary (score ()));
}

QString ScoreBoard::mult_id () const
{
  if (rules_ == WWDigi) return "gridsquare";
  switch (mult_type_) {
  case Country: return "country";
  case GridField:
  case Grid4: return "gridsquare";
  default: return QString {};
  }
}

ScoreBoard::Result ScoreBoard::score ()
{
  Result result;
  QMap<QString, BandMode> rows;         // band|mode
  QSet<QString> worked;                 // dupe keys
  QSet<QString> mults;                  // multiplier keys
  bool const wwdigi = rules_ == WWDigi;
  int const mult_type = wwdigi ? int (GridField) : mult_type_;
  bool const per_band = wwdigi ? true : mult_per_band_;
  bool const per_mode = wwdigi ? false : dupe_per_mode_;

  for (auto& qso : log_) {
    qso.points = 0;
    qso.dupe = false;
    if (!in_period (qso.time)) continue;        // period changed since it was logged

    auto const dupe_key = qso.call + '|' + qso.band + (per_mode ? '|' + qso.mode : QString {});
    if (worked.contains (dupe_key)) {
      qso.dupe = true;
      ++result.dupes;
      continue;
    }
    worked.insert (dupe_key);

    if (wwdigi) {
      // one point, plus one for each 3000 km between grid square centres
      auto const km = grid_distance (my_grid_, qso.grid);
      qso.points = 1 + (km > 0. ? int (km / 3000.) : 0);
    }
    else {
      qso.points = points_per_qso_;
    }

    QString mult;
    switch (mult_type) {
    case Country: mult = qso.country; break;
    case GridField: mult = qso.grid.left (2); break;
    case Grid4: mult = qso.grid.left (4); break;
    default: break;
    }
    bool new_mult = false;
    if (!mult.isEmpty () && !(mult_type == GridField && mult.size () < 2) && !(mult_type == Grid4 && mult.size () < 4)) {
      auto const mult_key = mult + (per_band ? '|' + qso.band : QString {});
      if (!mults.contains (mult_key)) {
        mults.insert (mult_key);
        new_mult = true;
      }
    }

    auto& row = rows[qso.band + '|' + qso.mode];
    row.band = qso.band;
    row.mode = qso.mode;
    ++row.qsos;
    row.points += qso.points;
    if (new_mult) ++row.mults;
    ++result.qsos;
    result.points += qso.points;
    if (new_mult) ++result.mults;
  }

  result.rows = rows.values ();
  std::sort (result.rows.begin (), result.rows.end (), [] (BandMode const& l, BandMode const& r) {
      auto const lm = band_metres (l.band);
      auto const rm = band_metres (r.band);
      return lm != rm ? lm > rm : l.mode < r.mode;
    });
  result.score = mult_id ().isEmpty ()
    ? qint64 (result.points)
    : qint64 (result.points) * qint64 (result.mults);
  return result;
}

QString ScoreBoard::summary (Result const& result) const
{
  if (mult_id ().isEmpty ()) {
    return tr ("Contest %1: %2 QSOs, %3 points").arg (contest_id_).arg (result.qsos).arg (result.points);
  }
  return tr ("Contest %1: %2 QSOs, %3 points x %4 mults = %5")
    .arg (contest_id_).arg (result.qsos).arg (result.points).arg (result.mults).arg (result.score);
}

QByteArray ScoreBoard::xml (Result const& result) const
{
  QByteArray data;
  QXmlStreamWriter w {&data};
  w.setAutoFormatting (true);
  w.writeStartDocument ();
  w.writeStartElement ("dynamicresults");
  w.writeTextElement ("contest", contest_id_);
  w.writeTextElement ("call", my_call_);
  w.writeTextElement ("ops", my_call_);

  w.writeStartElement ("class");
  w.writeAttribute ("power", power_);
  w.writeAttribute ("assisted", assisted_ ? "ASSISTED" : "NON-ASSISTED");
  w.writeAttribute ("transmitter", "ONE");
  w.writeAttribute ("ops", "SINGLE-OP");
  w.writeAttribute ("bands", "ALL");
  w.writeAttribute ("mode", "DIGI");
  w.writeAttribute ("overlay", "N/A");
  w.writeEndElement ();

  w.writeTextElement ("club", club_);
  w.writeTextElement ("soft", "JTDX-ON");
  w.writeTextElement ("version", QCoreApplication::applicationVersion ());

  w.writeStartElement ("qth");
  w.writeTextElement (my_grid_.size () >= 6 ? "grid6" : "grid4", my_grid_);
  w.writeEndElement ();

  auto const id = mult_id ();
  auto row = [&] (char const * element, QString const& band, QString const& mode, int value, bool mult) {
    w.writeStartElement (element);
    w.writeAttribute ("band", band);
    w.writeAttribute ("mode", mode);
    if (mult) {
      // both spellings are in use among loggers and scoreboards
      w.writeAttribute ("typ", id);
      w.writeAttribute ("type", id);
    }
    w.writeCharacters (QString::number (value));
    w.writeEndElement ();
  };

  w.writeStartElement ("breakdown");
  for (auto const& r : result.rows) row ("qso", board_band (r.band), r.mode, r.qsos, false);
  row ("qso", "total", "ALL", result.qsos, false);
  if (!id.isEmpty ()) {
    for (auto const& r : result.rows) row ("mult", board_band (r.band), r.mode, r.mults, true);
    row ("mult", "total", "ALL", result.mults, true);
  }
  for (auto const& r : result.rows) row ("point", board_band (r.band), r.mode, r.points, false);
  row ("point", "total", "ALL", result.points, false);
  w.writeEndElement ();

  w.writeTextElement ("score", QString::number (result.score));
  w.writeTextElement ("timestamp", QDateTime::currentDateTimeUtc ().toString ("yyyy-MM-dd HH:mm:ss"));
  w.writeEndElement ();
  w.writeEndDocument ();
  return data;
}

void ScoreBoard::arm_timer ()
{
  if (enabled_) timer_->start (interval_min_ * 60 * 1000);
  else timer_->stop ();
}

// timed posts go out only during the contest and once there is a QSO;
// "Send now" in the dialog (report_always) posts whatever there is
void ScoreBoard::post (bool report_always)
{
  if (pending_) return;
  if (!report_always) {
    if (!enabled_) return;
    // a last post may follow the end by up to one interval
    auto const now = QDateTime::currentDateTimeUtc ();
    if (!start_.isValid () || !end_.isValid () || now < start_ || now > end_.addSecs (interval_min_ * 60)) return;
  }
  auto const result = score ();
  if (!report_always && !result.qsos) return;
  QUrl const url {url_.trimmed ()};
  if (!url.isValid () || url.scheme ().isEmpty () || my_call_.isEmpty ()) {
    last_status_ = tr ("Scoreboard: check the address and the callsign");
    Q_EMIT status_message (last_status_);
    return;
  }
  QNetworkRequest request {url};
  request.setHeader (QNetworkRequest::ContentTypeHeader, "application/xml");
  request.setRawHeader ("User-Agent", "JTDX-ON");
  auto const user = user_.trimmed ().isEmpty () ? my_call_ : user_.trimmed ();
  request.setRawHeader ("Authorization", "Basic " + (user + ':' + password_).toUtf8 ().toBase64 ());
  auto reply = network_manager_->post (request, xml (result));
  pending_ = reply;
  connect (reply, &QNetworkReply::finished, this, [this, reply, report_always] {on_reply (reply, report_always);});
}

void ScoreBoard::on_reply (QNetworkReply * reply, bool report_always)
{
  pending_ = nullptr;
  reply->deleteLater ();
  auto const body = QString::fromUtf8 (reply->readAll ()).simplified ().left (200);
  int const http = reply->attribute (QNetworkRequest::HttpStatusCodeAttribute).toInt ();
  bool ok = reply->error () == QNetworkReply::NoError;
  // the Contest Online ScoreBoard answers in JSON, with its own status
  auto const json = QJsonDocument::fromJson (body.toUtf8 ()).object ();
  QString detail = body;
  if (!json.isEmpty ()) {
    auto const status = json.value ("status");
    int const code = status.isString () ? status.toString ().toInt () : status.toInt ();
    if (code && code != 200) ok = false;
    for (auto const& key : {"message", "msg", "description", "result"}) {
      if (json.value (key).isString ()) {detail = json.value (key).toString (); break;}
    }
  }
  QString status;
  if (ok) {
    status = tr ("Scoreboard: score sent at %1 UTC (%2)")
      .arg (QDateTime::currentDateTimeUtc ().toString ("HH:mm")).arg (detail.isEmpty () ? QString {"OK"} : detail);
  }
  else {
    status = tr ("Scoreboard: sending failed (%1)")
      .arg (!detail.isEmpty () ? detail : http ? QString {"HTTP %1"}.arg (http) : reply->errorString ());
  }
  // failures and changes of state are shown; a run of good posts stays quiet
  bool const changed = last_ok_ != int (ok);
  last_ok_ = int (ok);
  last_status_ = status;
  if (report_always || !ok || changed) Q_EMIT status_message (status);
}

void ScoreBoard::settings_dialog (QWidget * parent, QString const& my_callsign, QString const& my_grid)
{
  QDialog dialog {parent};
  dialog.setWindowTitle (QCoreApplication::applicationName () + " - " + tr ("Contest scoreboard"));

  // scoreboard
  auto board_box = new QGroupBox {tr ("Online scoreboard")};
  auto enable = new QCheckBox {tr ("Score the contest and send my score to the scoreboard")};
  enable->setChecked (enabled_);
  auto url = new QLineEdit {url_};
  auto user = new QLineEdit {user_.isEmpty () ? my_callsign : user_};
  auto password = new QLineEdit {password_};
  password->setEchoMode (QLineEdit::Password);
  auto interval = new QSpinBox;
  interval->setRange (1, 30);
  interval->setSuffix (tr (" min"));
  interval->setValue (interval_min_);
  auto board_form = new QFormLayout {board_box};
  board_form->addRow (enable);
  board_form->addRow (tr ("Address:"), url);
  board_form->addRow (tr ("User (callsign):"), user);
  board_form->addRow (tr ("Password:"), password);
  board_form->addRow (tr ("Send every:"), interval);
  board_form->addRow (new QLabel {tr ("The account is the one registered on the scoreboard site.")});

  // contest
  auto contest_box = new QGroupBox {tr ("Contest")};
  auto rules = new QComboBox;
  rules->addItem (tr ("WW Digi (distance points, grid fields per band)"), int (WWDigi));
  rules->addItem (tr ("Other contest (set the rules below)"), int (Generic));
  rules->setCurrentIndex (rules_ == Generic ? 1 : 0);
  auto contest_id = new QLineEdit {contest_id_};
  contest_id->setToolTip (tr ("Contest name as the scoreboard knows it (Cabrillo contest ID), for example WW-DIGI"));
  auto now = QDateTime::currentDateTimeUtc ();
  auto start = new QDateTimeEdit {start_.isValid () ? start_ : now};
  start->setTimeSpec (Qt::UTC);
  start->setDisplayFormat (date_format);
  start->setCalendarPopup (true);
  auto end = new QDateTimeEdit {end_.isValid () ? end_ : now.addSecs (24 * 3600)};
  end->setTimeSpec (Qt::UTC);
  end->setDisplayFormat (date_format);
  end->setCalendarPopup (true);
  auto points = new QSpinBox;
  points->setRange (1, 100);
  points->setValue (points_per_qso_);
  auto mult = new QComboBox;
  mult->addItem (tr ("None"), int (NoMult));
  mult->addItem (tr ("DXCC countries"), int (Country));
  mult->addItem (tr ("Grid fields (JO)"), int (GridField));
  mult->addItem (tr ("Grid squares (JO20)"), int (Grid4));
  mult->setCurrentIndex (qMax (0, mult->findData (mult_type_)));
  auto per_band = new QCheckBox {tr ("Multipliers count again on each band")};
  per_band->setChecked (mult_per_band_);
  auto per_mode = new QCheckBox {tr ("A station may be worked once per mode on each band (FT8 and FT4)")};
  per_mode->setChecked (dupe_per_mode_);
  auto contest_form = new QFormLayout {contest_box};
  contest_form->addRow (tr ("Rules:"), rules);
  contest_form->addRow (tr ("Contest ID:"), contest_id);
  contest_form->addRow (tr ("Start (UTC):"), start);
  contest_form->addRow (tr ("End (UTC):"), end);
  contest_form->addRow (tr ("Points per QSO:"), points);
  contest_form->addRow (tr ("Multipliers:"), mult);
  contest_form->addRow (per_band);
  contest_form->addRow (per_mode);
  contest_form->addRow (new QLabel {tr ("Only QSOs logged between start and end are counted.")});
  auto rules_changed = [=] {
    bool const generic = rules->currentData ().toInt () == Generic;
    points->setEnabled (generic);
    mult->setEnabled (generic);
    per_band->setEnabled (generic);
    per_mode->setEnabled (generic);
    if (!generic) contest_id->setText ("WW-DIGI");
  };
  connect (rules, static_cast<void (QComboBox::*) (int)> (&QComboBox::activated), &dialog, rules_changed);
  {
    bool const generic = rules_ == Generic;
    points->setEnabled (generic);
    mult->setEnabled (generic);
    per_band->setEnabled (generic);
    per_mode->setEnabled (generic);
  }

  // entry
  auto entry_box = new QGroupBox {tr ("My entry")};
  auto call = new QLineEdit {my_call_.isEmpty () ? my_callsign : my_call_};
  auto grid = new QLineEdit {my_grid.isEmpty () ? my_grid_ : my_grid};
  auto power = new QComboBox;
  power->addItems ({"HIGH", "LOW", "QRP"});
  power->setCurrentIndex (qMax (0, power->findText (power_)));
  auto assisted = new QCheckBox {tr ("Assisted")};
  assisted->setChecked (assisted_);
  auto club = new QLineEdit {club_};
  auto entry_form = new QFormLayout {entry_box};
  entry_form->addRow (tr ("Callsign:"), call);
  entry_form->addRow (tr ("Locator:"), grid);
  entry_form->addRow (tr ("Power:"), power);
  entry_form->addRow (assisted);
  entry_form->addRow (tr ("Club:"), club);

  // state
  auto state_box = new QGroupBox {tr ("Score")};
  auto state = new QLabel;
  state->setWordWrap (true);
  auto send_now = new QPushButton {tr ("Send now")};
  auto reset = new QPushButton {tr ("Clear the contest QSOs...")};
  auto state_buttons = new QHBoxLayout;
  state_buttons->addWidget (send_now);
  state_buttons->addWidget (reset);
  state_buttons->addStretch ();
  auto state_layout = new QVBoxLayout {state_box};
  state_layout->addWidget (state);
  state_layout->addLayout (state_buttons);

  auto apply = [=] {
    enabled_ = enable->isChecked ();
    url_ = url->text ().trimmed ();
    user_ = user->text ().trimmed ().toUpper ();
    password_ = password->text ();
    interval_min_ = interval->value ();
    rules_ = rules->currentData ().toInt ();
    contest_id_ = contest_id->text ().trimmed ();
    start_ = utc (start->dateTime ());
    end_ = utc (end->dateTime ());
    points_per_qso_ = points->value ();
    mult_type_ = mult->currentData ().toInt ();
    mult_per_band_ = per_band->isChecked ();
    dupe_per_mode_ = per_mode->isChecked ();
    my_call_ = call->text ().trimmed ().toUpper ();
    my_grid_ = grid->text ().trimmed ().toUpper ();
    power_ = power->currentText ();
    assisted_ = assisted->isChecked ();
    club_ = club->text ().trimmed ();
    write_settings ();
    arm_timer ();
  };
  auto show_state = [=] {
    auto const result = score ();
    auto text = summary (result);
    if (result.dupes) text += tr (" (%1 dupes not counted)").arg (result.dupes);
    if (!last_status_.isEmpty ()) text += '\n' + last_status_;
    state->setText (text);
  };
  show_state ();
  auto shown = connect (this, &ScoreBoard::status_message, &dialog, [=] (QString const&) {show_state ();});

  connect (send_now, &QPushButton::clicked, &dialog, [=] {
      apply ();
      show_state ();
      post (true);
    });
  connect (reset, &QPushButton::clicked, &dialog, [=, &dialog] {
      if (QMessageBox::Yes != QMessageBox::question (&dialog, dialog.windowTitle ()
                                                     , tr ("Clear the %1 QSOs kept for the contest score?\n"
                                                           "The JTDX-ON log itself is not touched.").arg (log_.size ()))) return;
      log_.clear ();
      save_log ();
      show_state ();
    });

  auto buttons = new QDialogButtonBox {QDialogButtonBox::Ok | QDialogButtonBox::Cancel};
  connect (buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
  connect (buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

  auto layout = new QVBoxLayout {&dialog};
  layout->addWidget (board_box);
  layout->addWidget (contest_box);
  layout->addWidget (entry_box);
  layout->addWidget (state_box);
  layout->addWidget (buttons);

  if (dialog.exec () == QDialog::Accepted) {
    apply ();
    if (end_ <= start_) {
      QMessageBox::warning (parent, dialog.windowTitle (), tr ("The contest end is not after its start: no QSO will be counted."));
    }
  }
  disconnect (shown);
}
