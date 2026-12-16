// ON6DP: Internet time check - see timecheck.h
#include "timecheck.h"
#include <QHostInfo>
#include <QHostAddress>
#include <QDateTime>
#include <QTimer>
#include <QRandomGenerator>

namespace
{
  // Cloudflare's service is meant for anyone; the volunteer pool and Google
  // come next when it does not answer
  char const * const servers[] = {"time.cloudflare.com", "pool.ntp.org", "time.google.com"};
  int const serverCount = int (sizeof servers / sizeof servers[0]);
  int const maxAddresses = 4;
  quint64 const unixEpoch = 2208988800ull;   // seconds from 1900 to 1970

  quint32 be32 (unsigned char const * p)
  {
    return (quint32 (p[0]) << 24) | (quint32 (p[1]) << 16) | (quint32 (p[2]) << 8) | quint32 (p[3]);
  }

  // an NTP time stamp (seconds since 1900 and a binary fraction) as ms since 1970
  qint64 ntpToMs (unsigned char const * p)
  {
    quint64 seconds = be32 (p);
    if (seconds < 0x80000000ull) seconds += 0x100000000ull;   // after the roll-over of 2036
    return qint64 ((seconds - unixEpoch) * 1000ull + ((quint64 (be32 (p + 4)) * 1000ull) >> 32));
  }
}

TimeCheck::TimeCheck (QObject * parent)
  : QObject {parent}
{
  timeout_ = new QTimer {this};
  timeout_->setSingleShot (true);
  watchdog_ = new QTimer {this};
  watchdog_->setSingleShot (true);
  connect (&socket_, &QUdpSocket::readyRead, this, [this] {readAnswers ();});
  connect (timeout_, &QTimer::timeout, this, [this] {if (busy_) finish ();});
  // a name look-up that never comes back must not block the next checks
  connect (watchdog_, &QTimer::timeout, this, [this] {
      if (!busy_) return;
      ++run_;
      busy_ = false;
      timeout_->stop ();
      socket_.abort ();
      Q_EMIT failed (tr ("no time server answered"));
    });
}

void TimeCheck::start ()
{
  if (busy_) return;
  busy_ = true;
  ++run_;
  server_ = -1;
  watchdog_->start (30000);
  tryNext ();
}

void TimeCheck::tryNext ()
{
  timeout_->stop ();
  ++server_;
  if (server_ >= serverCount)
    {
      busy_ = false;
      watchdog_->stop ();
      socket_.abort ();
      Q_EMIT failed (tr ("no time server answered"));
      return;
    }
  int const run = run_;
  int const server = server_;
  QHostInfo::lookupHost (QString::fromLatin1 (servers[server_]), this, [this, run, server] (QHostInfo const& info) {
      if (!busy_ || run != run_ || server != server_) return;   // an answer for an earlier question
      QList<QHostAddress> v4, v6;
      for (auto const& a : info.addresses ())
        {
          if (a.protocol () == QAbstractSocket::IPv4Protocol) v4 << a; else v6 << a;
        }
      QList<QHostAddress> const list = v4.isEmpty () ? v6 : v4;
      socket_.abort ();
      if (list.isEmpty () || !socket_.bind (QHostAddress {v4.isEmpty () ? QHostAddress::AnyIPv6 : QHostAddress::AnyIPv4}, quint16 (0)))
        {
          tryNext ();
          return;
        }
      sent_.clear ();
      have_ = false;
      wall_ = QDateTime::currentMSecsSinceEpoch ();
      clock_.start ();
      for (int i = 0; i < list.size () && i < maxAddresses; ++i)
        {
          // the server sends the transmit stamp back: a random number in it
          // tells its answer from anything else arriving on the port
          quint64 const nonce = QRandomGenerator::global ()->generate64 ();
          QByteArray packet (48, '\0');
          packet[0] = 0x23;       // no leap warning, version 4, client
          for (int b = 0; b < 8; ++b) packet[40 + b] = char ((nonce >> (56 - 8 * b)) & 0xff);
          sent_.insert (nonce, clock_.elapsed ());
          socket_.writeDatagram (packet, list.at (i), 123);
        }
      timeout_->start (2500);
    });
}

void TimeCheck::readAnswers ()
{
  while (socket_.hasPendingDatagrams ())
    {
      QByteArray data;
      data.resize (int (socket_.pendingDatagramSize ()));
      QHostAddress from;
      quint16 port {0};
      socket_.readDatagram (data.data (), data.size (), &from, &port);
      qint64 const arrived = clock_.elapsed ();
      if (!busy_ || data.size () < 48 || port != 123) continue;
      auto const p = reinterpret_cast<unsigned char const *> (data.constData ());
      quint64 const nonce = (quint64 (be32 (p + 24)) << 32) | quint64 (be32 (p + 28));
      auto const it = sent_.find (nonce);
      if (it == sent_.end ()) continue;         // not an answer to one of our questions
      qint64 const left = it.value ();
      sent_.erase (it);
      int const leap = p[0] >> 6;
      int const mode = p[0] & 7;
      int const stratum = p[1];
      // a server that is itself synchronised, and a filled-in answer
      if (mode != 4 || leap == 3 || stratum < 1 || stratum > 15 || !be32 (p + 40)) continue;
      qint64 const t0 = wall_ + left;           // question left, PC clock
      qint64 const t3 = wall_ + arrived;        // answer arrived, PC clock
      qint64 const t1 = ntpToMs (p + 32);       // question arrived, server clock
      qint64 const t2 = ntpToMs (p + 40);       // answer left, server clock
      double const delay = double ((t3 - t0) - (t2 - t1));
      double const offset = (double (t1 - t0) + double (t2 - t3)) / 2.;
      if (delay < -5.) continue;                // makes no sense
      if (!have_ || delay < bestDelay_)
        {
          have_ = true;
          bestDelay_ = delay < 0. ? 0. : delay;
          bestOffset_ = offset;
        }
    }
  if (busy_ && sent_.isEmpty ()) finish ();
}

void TimeCheck::finish ()
{
  timeout_->stop ();
  if (have_ && bestDelay_ <= 1000.)             // a slower answer says too little
    {
      busy_ = false;
      watchdog_->stop ();
      socket_.abort ();
      Q_EMIT measured (bestOffset_ / 1000., bestDelay_ / 1000., QString::fromLatin1 (servers[server_]));
    }
  else tryNext ();
}
