#ifndef DXCLUSTERWINDOW_H
#define DXCLUSTERWINDOW_H
// ON6DP: DX cluster window. Stays connected (telnet) to the DX cluster chosen
// in Settings > Reporting, lists the spots as they arrive, filters them by
// mode (FT8 / FT4 / FT2 / CW / SSB / RTTY / other) and reports a click on a
// spot so that the main window can tune the rig. Spots on the QO-100
// satellite have a box of their own, whatever their mode. The main window
// also sends its own spots through this connection when it is up.
#include <QDialog>
#include <QDateTime>
#include <QTcpSocket>
#include <functional>
class QLabel;
class QCheckBox;
class QPushButton;
class QTableWidget;
class QTimer;
class QSettings;

class DXClusterWindow : public QDialog
{
  Q_OBJECT
public:
  // node: "NAME host:port" or "host:port"; login: callsign used to log in;
  // digimode: "FT8" / "FT4" / "FT2" when the frequency (Hz) lies on a working
  // frequency of that mode, otherwise empty
  DXClusterWindow (QSettings * settings
                   , std::function<QString ()> node
                   , std::function<QString ()> login
                   , std::function<QString (qint64)> digimode
                   , QWidget * parent = nullptr);

  bool isConnected () const;
  bool sendCommand (QString const& command);
  void saveState ();              // at program exit
  void restoreState ();           // at program start

  Q_SIGNAL void spotClicked (QString const& call, qint64 frequency, QString const& mode);

private:
  enum Column {ColTime, ColFreq, ColCall, ColMode, ColSpotter, ColComment, ColCount};
  void connectNow ();
  void disconnectNow ();
  void readData ();
  void handleLine (QString const& line);
  void addSpot (QString const& utc, double kHz, QString const& call, QString const& spotter, QString const& comment, bool atTop);
  QString spotMode (double kHz, QString const& comment) const;
  bool modeShown (QString const& mode) const;
  bool rowShown (int row) const;
  void applyFilters ();
  void setStatus (QString const& text);

  QSettings * settings_;
  std::function<QString ()> node_;
  std::function<QString ()> login_;
  std::function<QString (qint64)> digimode_;
  QTcpSocket socket_;
  QByteArray buffer_;
  QString host_;
  bool wanted_ {false};           // the user wants the connection (reconnect when it drops)
  bool logged_ {false};           // our login has been sent
  QDateTime historyUntil_;        // answers to sh/dx are listed below the live spots
  QLabel * status_;
  QPushButton * connectButton_;
  QCheckBox * cbFT8_, * cbFT4_, * cbFT2_, * cbCW_, * cbSSB_, * cbRTTY_, * cbOther_, * cbQO100_;
  QTableWidget * table_;
  QTimer * loginTimer_;
  QTimer * reconnectTimer_;
};
#endif
