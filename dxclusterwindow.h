#ifndef DXCLUSTERWINDOW_H
#define DXCLUSTERWINDOW_H
// ON6DP: DX cluster window. Stays connected (telnet) to the DX cluster chosen
// in Settings > Reporting, lists the spots as they arrive and reports a click
// on a spot so that the main window can tune the rig. The main window also
// sends its own spots through this connection when it is up.
// Laid out like the "Messages DX" window of SWISSLOG Web: mode and band
// buttons, DXCC / continent / CQ zone filters, a filter box above each column,
// newest spot on top or at the bottom, colours for a new DXCC / new band / new
// mode (from the JTDX-ON log) and a LoTW column. QO-100 button: only the spots
// on the QO-100 satellite, whatever their mode.
#include <QDialog>
#include <QDateTime>
#include <QTcpSocket>
#include <QSet>
#include <QList>
#include <QVector>
#include <functional>
class QLabel;
class QCheckBox;
class QPushButton;
class QLineEdit;
class QShowEvent;
class QResizeEvent;
class QTableWidget;
class QTimer;
class QSettings;
class QWidget;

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

  // what the log knows of a spotted station: "continent,country,CQ zone,ITU zone"
  // (as LogBook::getDXCC), status 0 = worked on this band and mode, 1 = new
  // DXCC, 2 = new band, 3 = new mode; lotw = LoTW user
  struct SpotInfo {QString country; int status {0}; bool lotw {false};};
  void setSpotInfo (std::function<SpotInfo (QString const& call, qint64 frequency, QString const& mode)> info) {info_ = info;}

  Q_SIGNAL void spotClicked (QString const& call, qint64 frequency, QString const& mode);

private:
  enum Column {ColTime, ColSpotter, ColFreq, ColCall, ColMode, ColComment, ColLotw, ColCountry, ColCount};
  struct Spot
  {
    QString utc, call, spotter, comment, mode, band, cont, country;
    double kHz {0.};
    int cqz {0}, status {0};
    bool qo100 {false}, lotw {false};
  };
  void connectNow ();
  void disconnectNow ();
  void readData ();
  void handleLine (QString const& line);
  void addSpot (QString const& utc, double kHz, QString const& call, QString const& spotter, QString const& comment, bool history);
  QString spotMode (double kHz, QString const& comment) const;
  static QString bandOf (double kHz, bool qo100);
  bool shown (Spot const& s) const;
  void insertRow (int row, Spot const& s, int index);
  void render ();                 // the whole list again, after a filter or order change
  void updateCount ();
  void placeFilters ();           // the column filter boxes follow the column widths
  void drawButtons ();
  void setStatus (QString const& text);
protected:
  void showEvent (QShowEvent * e) override;
  void resizeEvent (QResizeEvent * e) override;
private:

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
  std::function<SpotInfo (QString const&, qint64, QString const&)> info_;
  QList<Spot> spots_;             // newest first
  QList<Spot> queue_;             // spots received during a pause
  QSet<QString> modes_, bands_, conts_;   // empty = all
  bool paused_ {false};
  QLabel * status_;
  QLabel * count_;
  QPushButton * connectButton_;
  QPushButton * pauseButton_;
  QPushButton * qoButton_;
  QList<QPushButton *> modeButtons_, bandButtons_, contButtons_;
  QPushButton * allModes_, * allBands_;
  QLineEdit * dxcc_, * zone_;
  QCheckBox * newTop_, * colours_;
  QWidget * filterBar_;
  QVector<QLineEdit *> colFilters_;
  QTableWidget * table_;
  QTimer * loginTimer_;
  QTimer * reconnectTimer_;
};
#endif
