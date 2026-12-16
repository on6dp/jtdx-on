#ifndef TIMECHECK_H
#define TIMECHECK_H
// ON6DP: compares the PC clock with Internet time (SNTP, RFC 4330). FT8 and
// its relatives need the clock right to well under a second. One measurement
// asks up to four machines of a time service at once and keeps the answer
// that came back fastest; the next service is tried when none answers.
#include <QObject>
#include <QUdpSocket>
#include <QElapsedTimer>
#include <QHash>
#include <QString>
class QTimer;

class TimeCheck : public QObject
{
  Q_OBJECT
public:
  explicit TimeCheck (QObject * parent = nullptr);

  void start ();                  // one measurement, unless one is running
  bool busy () const {return busy_;}

  // offset: seconds to add to the PC clock to get the right time (positive:
  // the PC clock is late); delay: round trip to the server, seconds
  Q_SIGNAL void measured (double offset, double delay, QString const& server);
  Q_SIGNAL void failed (QString const& reason);

private:
  void tryNext ();
  void readAnswers ();
  void finish ();

  QUdpSocket socket_;
  QElapsedTimer clock_;           // counts from the moment wall_ was read
  qint64 wall_ {0};               // PC clock, ms since 1970, when clock_ was started
  QHash<quint64, qint64> sent_;   // our questions still open: nonce -> clock_ when sent
  QTimer * timeout_;
  QTimer * watchdog_;
  int server_ {-1};
  int run_ {0};
  bool busy_ {false};
  bool have_ {false};
  double bestDelay_ {0.};         // ms
  double bestOffset_ {0.};        // ms
};
#endif
