// ON6DP: live contest score, posted to an online scoreboard.
//
// JTDX-ON keeps a small contest log of its own (QSOs logged inside the
// contest period), scores it and posts the result every few minutes as a
// "dynamicresults" XML document, the format contest loggers such as N1MM+
// send to the Contest Online ScoreBoard (https://contestonlinescore.com/post/).
// No contest logger is needed beside JTDX-ON.

#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <QObject>
#include <QList>
#include <QDateTime>
#include <QString>
#include <QByteArray>

class QSettings;
class QNetworkAccessManager;
class QNetworkReply;
class QTimer;
class QWidget;

class ScoreBoard final
  : public QObject
{
  Q_OBJECT

public:
  explicit ScoreBoard (QSettings * settings, QObject * parent = nullptr);

  bool enabled () const {return enabled_;}

  // a QSO was logged; kept only when enabled and inside the contest period
  void add_qso (QString const& call, QString const& grid, QString const& band, QString const& mode
                , QDateTime const& time_on, QString const& country, QString const& my_grid);

  void settings_dialog (QWidget * parent, QString const& my_callsign, QString const& my_grid);

  Q_SIGNAL void status_message (QString const&) const;

private:
  enum Rules {WWDigi, Generic};
  enum MultType {NoMult, Country, GridField, Grid4};

  struct QSO
  {
    QString call, grid, band, mode, country;
    QDateTime time;                     // UTC
    int points {0};                     // filled by score ()
    bool dupe {false};                  // filled by score ()
  };

  struct BandMode                       // one breakdown row
  {
    QString band, mode;
    int qsos {0};
    int points {0};
    int mults {0};
  };

  struct Result
  {
    QList<BandMode> rows;
    int qsos {0};
    int dupes {0};
    int points {0};
    int mults {0};
    qint64 score {0};
  };

  void read_settings ();
  void write_settings () const;
  void load_log ();
  void save_log () const;
  bool in_period (QDateTime const& utc) const;
  Result score ();
  QString mult_id () const;             // scoreboard multiplier name
  QString summary (Result const&) const;
  QByteArray xml (Result const&) const;
  void post (bool report_always);
  void on_reply (QNetworkReply *, bool report_always);
  void arm_timer ();

  QSettings * settings_;
  QNetworkAccessManager * network_manager_;
  QTimer * timer_;
  QNetworkReply * pending_ {nullptr};
  QList<QSO> log_;
  QString last_status_;
  int last_ok_ {-1};                    // -1 nothing sent yet, else the last post succeeded

  bool enabled_ {false};
  QString url_;
  QString user_;
  QString password_;
  int interval_min_ {2};

  QString contest_id_;
  int rules_ {WWDigi};
  int points_per_qso_ {1};
  int mult_type_ {Country};
  bool mult_per_band_ {true};
  bool dupe_per_mode_ {false};
  QDateTime start_;                     // UTC
  QDateTime end_;                       // UTC

  QString my_call_;
  QString my_grid_;
  QString power_;                       // HIGH, LOW, QRP
  bool assisted_ {true};
  QString club_;
};

#endif
