# JTDX-ON user guide

Version 1.20 · 31 December 2026 · ON6DP

This guide also opens inside JTDX-ON with the F1 key (Help menu).

## Overview

JTDX-ON is a program for weak-signal digital modes (FT8, FT4, FT2, JTTY and the other JTDX modes), for Windows and Linux. It is put together by Paul, ON6DP, and is downloaded from [github.com/on6dp/jtdx-on](https://github.com/on6dp/jtdx-on/releases).

It starts from JTDX-VU by Manoj, VU2CPL, itself built on JTDX 2.2.159 (UA3DJY and ES1JA) and on WSJT-X (K1JT and the WSJT group). Everything JTDX does is still there. This guide mainly describes what is added, as of version 1.20.

What JTDX-ON adds itself:

- a DX Cluster window that receives spots, with a click to change frequency;
- sending your own spots to the DX Cluster of your choice;
- answering two stations at once in FT8;
- decoding the SuperFox signal of DXpeditions (Super Hound mode);
- sending QSOs directly to SWISSLOG Web;
- sending the contest score to an online scoreboard;
- a maximum receive sensitivity preset;
- updating Hamlib with a button;
- a Windows installer and a Linux package.

What it takes over from JTDX-VU: the FT2 and JTTY modes, the band buttons, operation through the QO-100 satellite, profiles, Club Log alerts, the DXCC country and US state display, FlexRadio and TCI control.

The published versions are test versions, numbered "rc". The JTDX-ON additions are tried on the air but not yet proven by long use. Keep your usual JTDX installed alongside: JTDX-ON does not change it.

## Installing and updating

All versions are on the [Releases](https://github.com/on6dp/jtdx-on/releases) page of the repository. Each version offers three files.

| File | For which system | How to install it |
| --- | --- | --- |
| `JTDX-ON-<version>-windows-x64-setup.exe` | Windows 10 / 11, 64-bit | Run the installer |
| `JTDX-ON-<version>-windows-x64.zip` | Windows, no installation | Unzip into a folder, run `bin\jtdx.exe` |
| `JTDX-ON-<version>-linux-amd64.deb` | Ubuntu 22.04+, Debian 12+, Mint 21+ (64-bit PC) | `sudo apt install ./JTDX-ON-<version>-linux-amd64.deb` |

### Windows

The installer does not ask for administrator rights. It installs the program in `%LOCALAPPDATA%\Programs\JTDX-ON`, adds it to the Start menu and offers a desktop icon. It is in French, English and Dutch.

Windows may show "unknown publisher", because the program is not signed. Click **More info**, then **Run anyway**.

### Linux

After installing the package, start **JTDX-ON** from the applications menu or type `jtdx` in a terminal. To use the CAT serial port, add yourself once to the `dialout` group, then log out and in again:

```
sudo usermod -aG dialout $USER
```

Hamlib 4.7 is built into the package. The package is installed and started automatically on Ubuntu 22.04 and 24.04 and on Debian 12 and 13 each time it is built, but it has seen little use on the air so far.

### Where the settings and the log are

| System | Settings | Log and data |
| --- | --- | --- |
| Windows | `C:\Users\<you>\AppData\Local\JTDX-ON\JTDX-ON.ini` | `C:\Users\<you>\AppData\Local\JTDX-ON` |
| Linux | `~/.config/JTDX-ON.ini` | `~/.local/share/JTDX-ON` |

The menu **File › Open log directory** opens that folder. The log file `wsjtx_log.adi` must be directly in it, not in the `save` subfolder. Without it, every station is shown as new.

On its first start, JTDX-ON takes over the settings and the log of your JTDX (folder `AppData\Local\JTDX`). The original folder is not changed.

### Updating

1. Close JTDX-ON.
2. Download the new version and install it over the old one, in the same folder.
3. Start it again: the window title shows the version number.

Your settings and your log are kept. JTDX-ON checks once a day whether a newer version exists and offers it. For as long as a newer version is out, a green **New version …** button stays at the right of the menu bar: a click shows what is new, with the download button. **Help › Check for Updates...** runs that check on demand.

### Several configurations: profiles

A profile is a complete set of settings with its own log: one per rig, or one for QO-100. The menu **Profile › New profile from current...** copies the current settings under a new name. Choosing another profile in that menu restarts the program, and the window title becomes "JTDX-ON - name".

A normal start reopens the last profile used. The command line `jtdx.exe -r name` opens the profile "name" directly.

## First setup

Everything is set in **File › Settings...** (F2 key). Four settings are enough to decode and transmit: the callsign, the grid locator, the link to the rig and the audio.

### Callsign and grid

**General** tab, **Station Details** box: fill in **My Call** and **My Grid**.

### Link to the rig: the Radio tab

| Setting | What to put |
| --- | --- |
| **Rig** | The rig model |
| **Serial Port** | The COM port of the CAT |
| **Baud Rate** | Exactly the speed set in the rig's CAT menu |
| **Data Bits**, **Stop Bits** | "Default" suits most rigs |
| **Handshake** | **None**, unless the rig uses RTS flow control |
| **PTT Method** | **CAT**, or **RTS** / **DTR** on the interface port |
| **Mode** | **Data/Pkt** |
| **Split Operation** | **Fake It** |

Click **Test CAT**: the button turns green when the rig answers, red otherwise. The test can take about twenty seconds. Then click **OK** to save.

**Test PTT** is a switch: a first click puts the rig into transmit, a second one brings it back to receive. Do this test at reduced power.

Three points avoid most failures:

- **One port, one program.** Two programs cannot open the same COM port. Close any other program that controls the rig.
- **Yaesu rigs on USB.** The rig creates two COM ports. The CAT is on the one Device Manager calls "Enhanced COM Port". The other, "Standard", is only for PTT by RTS or DTR.
- **"Default" is not "None".** For some rigs the default handshake is hardware flow control. If the rig's menu has CAT RTS disabled, choose **None**.

### Audio: the Audio tab

In the **Soundcard** box, choose as **Input** and **Output** the sound card connected to the rig. For a rig with a built-in sound card it is usually called "USB Audio CODEC".

In the main window, the level indicator at the bottom right must react to band noise. If it stays at 0 dB, no audio is arriving: check the chosen input. The two sliders at the top right set the level of the transmitted audio (**TX**) and the gain of the received audio (**RX**); leave **RX** at 0.

### PC clock

The PC clock must be right to within one second, otherwise nothing decodes. The **DT** column of the decodes shows the offset: if it is more than one second for every station, synchronise the PC clock over the Internet.

JTDX-ON itself compares the PC clock with Internet time, at start and then every 15 minutes. The result is shown at the bottom right of the window:

| Display | Meaning |
| --- | --- |
| **Clock OK** | The PC clock is right to within 0.1 s. |
| **Clock corrected** (yellow) | The PC clock is off: JTDX-ON has corrected the time it works with. |
| **Clock wrong** (orange) | The PC clock is off and nothing is corrected: correction unticked, or more than one hour off. |
| **Clock ?** | No time server answered: no Internet, or UDP port 123 blocked. |

The menu **File › Internet time check...** lets you switch off this check or the correction, and run a check at once. The clock of Windows itself is never changed: the other programs still need the time synchronisation of Windows or a program made for that. The **Sync** button (FT8) is still there: it shifts JTDX-ON's time from the decoded stations, and a right click on that button undoes the shift.

## The main window

The window is the JTDX one: decodes on the left, your QSO on the right, controls in the middle and at the bottom. JTDX-ON adds a row of band buttons and a few buttons.

| Area | What it is for |
| --- | --- |
| Row of buttons at the top (160m … 6m, QO-100) | One click goes to the working frequency of that band for the current mode. The active band is green. |
| **New only** box | Shows only the decodes that get a "new" colour (new DXCC, new band…). |
| **Band Activity** pane (left) | All decodes: UTC time, report in dB, time offset DT, audio frequency, message, country. |
| **Rx Frequency** pane (right) | The messages on your receive frequency and those that contain your callsign. |
| **DX Call**, **DX Grid** | The station you are calling. A double-click on a decode fills them in. |
| **Tx … Hz**, **Rx … Hz** | Your transmit and receive audio frequencies within the passband. |
| **TX** and **RX** sliders | Level of the transmitted audio and gain of the received audio (−20 to +20 dB, 0 = as received). |
| **Tx 1** to **Tx 6** | The six standard messages of the QSO. |
| RX / TX progress bar (bottom) | The progress of the period, across the whole width of the window: green with "RX" while receiving, red with "TX" while transmitting, with the seconds gone. |
| Status bar (very bottom) | Current mode, transmit watchdog (WD), time check, messages from the program. |

### The control buttons

| Button | Effect |
| --- | --- |
| **Enable Tx** | Allows transmission at the next period. |
| **Halt Tx** | Stops transmitting immediately. |
| **Log QSO** | Logs the QSO. |
| **Erase** | Left click: clears the left pane. Right click: clears the right pane. Double-click: both. |
| **Clear DX** | Clears the DX call and grid. |
| **Monitor** | Starts or stops receiving. |
| **Tune** | Transmits a pure carrier to tune the antenna. |
| **AutoTX** | A double-click on a callsign enables transmission at once. |
| **AutoSeq** | Sequences the QSO messages by itself. The digit on the button is the option chosen in the AutoSeq menu. |
| **Auto CQ** | After each logged QSO, calls CQ again or answers the next caller, until the time limit. |
| **1 QSO** | Stops transmitting after the current QSO. |
| **AnsB4** | Also answers stations already worked. |
| **Fox/Hound** | Hound mode for DXpeditions. Green when active. |
| **SuperFox** | SuperFox decoding. Green when active. |
| **Filter**, **AGCc**, **SWL mode**, **Decode** | JTDX decoding aids: narrow filter on your frequency, AGC compensation, reinforced decoding, decoding the last period again. |

The band buttons to show are chosen in **View › Band & Mode Buttons...**. Modes are changed in the **Mode** menu; the same window can also show mode buttons.

### Right-click on a decode

A right-click on a decoded line offers three actions:

- **Call … now**: the station enters a queue and AutoSeq calls it as soon as it is decoded again.
- **Queue … (wait for his CQ)**: the same, but the call waits for its next CQ or the end of its QSO.
- **Ignore … (never answer)**: AutoSeq never answers that station again.

The queue and the list of ignored stations are shown above the right pane. A right-click on them removes a station.

## Modes

The mode is chosen in the **Mode** menu. JTDX-ON keeps all the JTDX modes (FT8, FT4, JT65, JT9, T10, WSPR-2) and adds FT2 and JTTY, taken over from JTDX-VU.

| Mode | Period | Use | Note |
| --- | --- | --- | --- |
| FT8 | 15 s | The most used mode, DX and everyday contacts | Answering two stations and SuperFox work in this mode only |
| FT4 | 7.5 s | Contests and fast QSOs | Logged in ADIF as MFSK / FT4 |
| FT2 | 3.75 s | Very fast QSOs | The FT4 protocol at twice the speed |
| JTTY | No period | Keyboard chat, RTTY style | Macros and free typing |

### FT8 and FT4

A QSO is made as in JTDX: double-click a station calling CQ, then **AutoSeq** sequences report, RR73 and 73. With **Enable Tx** on, transmission starts at the next period.

### FT2

FT2 uses its own frequencies, taken from MSHV: 14.084 MHz, 7.052 MHz and 21.144 MHz among others. The band buttons lead to them when FT2 is the current mode. To get an FT2 button, tick it in the window View › Band & Mode Buttons.

### JTTY

JTTY is a keyboard mode with no fixed period, ported from a test version of WSJT-X 3.2. When it is chosen the window changes: the controls that belong to the FT modes disappear and a macro panel takes the bottom.

- **24 macros** in three banks: F1 to F8, Shift+F1 to F8 and Alt+F1 to F8. They are edited in **Settings › JTTY**.
- **Variables** in macros: `%M` your callsign, `%H` the DX callsign, `%RST` the report sent, `%N` the serial number, `%NAME` his name.
- **`%LOG`** in a macro logs the QSO when that macro is sent.
- **Type-ahead**: a macro started during a transmission goes out as soon as the previous one is finished. Esc or **Halt Tx** empties the queue.
- A click on a callsign in the decodes or in the **Calls heard** list puts it in DX Call.

JTTY QSOs are logged in ADIF as MFSK / JTTY. As this mode comes from a test version of WSJT-X, its format may still change.

## DX Cluster

JTDX-ON connects to a DX Cluster in two ways: a window that shows the spots received, and a button that sends your own spots. Both use the cluster chosen in **Settings › Reporting**.

### Choosing the cluster

In **Settings › Reporting**, **Network Services** box:

1. Tick **Enable DX Cluster Spotting**.
2. Choose a cluster in the list (OP0P, ON0DXC, VE7CC-1, W3LPL, NC7J, K1TTT, GB7MBC, DXFUN, AE5E), or type your own as `NAME host:port`. Without a port number, 7300 is used.
3. Leave the login box empty to connect with your callsign. If another program is already connected to that cluster with your callsign, use a different suffix, for example `ON6DP-7`.

### The spot window

The menu **View › DX Cluster...** opens the window. Click **Connect**: the status line shows "Connected to … as …". If the link drops, JTDX-ON tries again by itself after 30 seconds.

| Item | Role |
| --- | --- |
| **Modes:** buttons All, FT8, FT4, FT2, SSB, CW, RTTY, JTTY, Other | Choose the modes shown (in blue). **All** (in green) = no mode filter. |
| **Bands:** buttons All, 160 … 2, 70cm, 13cm | Choose the bands shown. The counter on the right gives "spots shown / spots received". |
| **DXCC**, **Continents**, **CQ zone** | Prefixes or countries (e.g. `DL, F, !ON`; `!` = exclude), continents AF … SA, CQ zones (e.g. `14, 15-16`). The ✕ button clears them. |
| **QO-100** button | In green: only the spots of the QO-100 satellite (downlink 10489.5 to 10490 MHz, or uplink 2400 to 2400.5 MHz), whatever their mode. Choosing another band switches it off. |
| **❚❚** button | Pauses the list; the spots received meanwhile are added on resume. |
| **Options** | **Newest on top** (otherwise at the bottom), **Colours**: red background = new DXCC, orange = new band, blue = new mode on this band (from the JTDX-ON log). **✕ All filters** removes every filter. |
| Columns GMT, DX de, Freq, DX station, Mode, Comments, LoTW, Country | One spot per line. Above each column, a filter box (wildcards `*` and `?`, several patterns separated by commas, `!` in front = exclude; empty = no filter). **L** = LoTW user. The last 30 spots of the cluster are requested on connection, and the list keeps 500 lines. |
| **Clear** button | Empties the list. |

A click on a spot tunes the rig to it:

- **FT8, FT4 or FT2 spot**: JTDX-ON changes mode and band, and puts the callsign in DX Call.
- **CW, SSB or RTTY spot**: the rig goes to the frequency and the mode of the spot, and **Enable Tx** is switched off, so as not to transmit FT8 on that frequency.
- **QO-100 spot**: on FT8, FT4 or FT2, JTDX-ON goes to the QO-100 channel. On CW or SSB, the rig is tuned through the **QO-100 rig IF** (**Settings › Frequencies**): the IF shifts by as much as the spot is away from 10489.540 MHz. With no IF set, go to the QO-100 band first.

The mode of a spot is read from its comment. When the comment does not say, it is deduced from the frequency, from the working frequencies of the FT modes and the Region 1 band plan. That deduction can be wrong.

### Sending a spot

1. The callsign of the station must be in **DX Call**.
2. Left-click the **DX Call** button: the spot is sent, and the button shows "Spotted".

The spot contains the real frequency of the station (rig frequency plus receive audio frequency), its callsign and the mode. The **Spt** box shows a line where you can add your own text; `#D` inserts the distance there, `#G` both grids and `#R` the report.

If the spot window is connected, the spot goes through its link. Otherwise JTDX-ON opens a link for the time it takes to send.

## Answering two stations at once

In FT8, JTDX-ON can run two QSOs in parallel when two stations call you in the same period. The option is in **AutoSeq › Answer 2 callers at once (FT8, second signal 60 Hz higher)**. It is off by default.

The first station gets its messages as usual. The second gets its own on a second signal, 60 Hz above the first (60 Hz below if your audio frequency is above 2900 Hz). Each QSO follows the standard sequence, and each is logged.

| Point | What to know |
| --- | --- |
| Power | When both signals are transmitted together, each goes out at half amplitude, about 6 dB less. With a single QSO, power is full. |
| Linearity | Two simultaneous signals need a clean transmission: set the audio level so that the ALC does not act. |
| Number of stations | One extra station at a time. The other callers wait. |
| Giving up | The second QSO is dropped after 2 minutes without an answer from the station. |
| Modes | FT8 only. |

This function has seen little use on the air so far. Watch your first double QSOs in the log.

## DXpeditions: Fox/Hound and SuperFox

JTDX-ON can call a DXpedition that operates in Fox mode (you are then a "Hound") and decode a DXpedition in SuperFox. It cannot transmit as Fox or as SuperFox: those roles belong to the DXpedition.

| Function | Where to switch it on | What it does |
| --- | --- | --- |
| Hound mode | **Fox/Hound** button, or **DXpedition › Enable hound mode** | Adapts the call and the sequence to the rules of WSJT-X DXpedition mode and of MSHV multi-answer mode. |
| Frequency control | **DXpedition › Use hound TX frequency control** | Moves your transmit frequency as the Fox asks, on the special DXpedition frequencies. |
| Super Hound mode | **SuperFox** button, or **DXpedition › Enable Super Hound mode (decode SuperFox)** | Decodes the SuperFox signal as well. |

Both buttons are green when the function is on and grey otherwise.

### Hound mode

Switch it on when the DXpedition announces "Fox/Hound" operation, on the frequency it gives. Then call it like an ordinary station: JTDX-ON follows the sequence of that mode. Switch Hound mode off to return to normal operation.

### Super Hound mode

A SuperFox signal is about 1.5 kHz wide and is only transmitted in the even periods (seconds 00 and 30). The ordinary decoder cannot read it.

1. Go to FT8 on the frequency announced by the DXpedition.
2. Switch **SuperFox** on. The receive frequency moves to 750 Hz, where the Fox signal normally starts.
3. The Fox's messages appear in **Band Activity** like normal FT8 decodes. **AutoSeq** therefore handles them as usual.

The Fox is searched within 50 Hz of your receive frequency. If it is not on 750 Hz, put the Rx frequency on the low edge of its signal.

Two limits to know:

- **The Fox's signature is not verified.** WSJT-X checks online that the SuperFox really is the announced DXpedition. JTDX-ON does not: a fake Fox would not be flagged.
- **Not yet validated on a real DXpedition.** The decoder, taken from WSJT-X, decodes a test signal at −12 dB every time the program is built. The display and the rest of the QSO still await a real trial.

## QO-100 satellite

The **QO-100** band button puts JTDX-ON on the FT8 channel of the satellite: 10489.540 MHz downlink and 2400.040 MHz uplink. QSOs made this way are logged as satellite QSOs, in the form LoTW expects.

### Setup with a transverter

The rig does not work on 10 GHz but on an intermediate frequency (IF), for example 432.540 MHz or 28.540 MHz. Tell JTDX-ON which one:

1. Open **Settings › Frequencies**, **Frequency Calibration** box.
2. In the **QO-100 rig IF** box, type the frequency the rig must take for the QO-100 channel, in MHz (for example `432.540`).
3. Click **OK**, then choose the **QO-100** band.

JTDX-ON then shows 10489.540 MHz and sends the IF to the rig over CAT.

### What is written in the log

| ADIF field | Value |
| --- | --- |
| `FREQ`, `BAND` | The uplink: 2400.040 MHz, 13cm |
| `FREQ_RX`, `BAND_RX` | The downlink: 10489.540 MHz, 3cm |
| `PROP_MODE` | SAT |
| `SAT_NAME` | QO-100 |
| `SAT_MODE` | SX |

The "new DXCC" and "new band" colours are worked out on the 13cm band, the one these QSOs are logged on.

Two precautions:

- **Without that box filled in and without the QO-100 band chosen**, a QSO made on 432.540 MHz is logged as an ordinary 70 cm QSO.
- **One IF per profile.** If you use two transverters (IF on 70 cm and on 2 m, for example), create a profile for each in the **Profile** menu.

## Logging

Every logged QSO is written to the file `wsjtx_log.adi` in the data folder, then passed on to the programs and services you have enabled. Everything is set in **Settings › Reporting**, except SWISSLOG Web and Club Log, which have their own window in the **File** menu.

### Logging a QSO

In the **Logging** box, choose between two ways of working:

- **Prompt me to log QSO**: a confirmation window opens at the end of the QSO, and nothing is logged until you click OK.
- **Enable automatic logging of QSO**: the QSO is logged without any action.

The **Log QSO** button logs the current QSO at any time. Automatic logging does not log the same callsign twice on the same band and mode within 10 minutes.

### Sending QSOs to a logger on the PC

| Route | Setting in the Reporting tab | What is sent |
| --- | --- | --- |
| Primary UDP server | **Primary UDP Server** box: address, port, and the box **Enable sending logged QSO ADIF data** | Decodes, program status and every logged QSO, in the WSJT-X format |
| Second UDP server | **2nd UDP server**, **UDP port**, box **Enable sending to secondary UDP server** | The QSO in ADIF |
| TCP server | **TCP server**, **TCP port**, box **Enable sending to TCP server** | The QSO in ADIF |

The primary UDP server is the route used by most loggers (Swisslog, Log4OM, Logger32) and by helper programs such as GridTracker. The port number must be the same in JTDX-ON and in the logger; the logger's manual says which one. A logger without a direct link can always import the file `wsjtx_log.adi`.

The original values are port 2237 for the primary UDP server, 2333 for the second UDP server and 52001 for the TCP server. The three routes do not send the same thing: a logger that expects the WSJT-X format does not recognise the ADIF text of the second UDP server. Tick the sending to the TCP server only if a program listens on that port; otherwise every logged QSO shows an error message.

### SWISSLOG Web

JTDX-ON sends every logged QSO to SWISSLOG Web over the Internet.

1. In SWISSLOG Web, open **File › External programs (API)...** and click **Create the key**. The key is shown only once: copy it.
2. In JTDX-ON, open **File › SWISSLOG Web...**.
3. Tick **Send every logged QSO to SWISSLOG Web**, check the **Address** and paste the **Key**.
4. Click **Test the key**. The expected answer is "OK - log …, SWISSLOG Web …".
5. Click **OK**.

The window shows the number of **QSOs waiting to be sent** and the **Last sending**: time, result and response time of the server. Without Internet, the QSO is kept in a waiting file and sent again by itself every minute.

The key is stored in clear text in the settings file. SWISSLOG Web discards duplicates: a QSO that arrives by two routes is added only once.

### Club Log

The window **File › Club Log & Alerts...** is not for sending QSOs. It makes your Club Log log the reference for what is new: with the option on, the "new DXCC", "new band" and "new mode" colours are worked out from Club Log and not from `wsjtx_log.adi`.

You need your Club Log e-mail address, your callsign and an application password created on the Club Log site. Under Windows that password is kept in the Credential Manager, not in the settings file. The log is downloaded at start-up when the local copy is old, or with the refresh button.

The same window sets the alerts for the entities you still need (new DXCC, new band, new mode), by desktop notification or by Telegram.

### eQSL and PSK Reporter

The **Network Services** box of the Reporting tab contains **Enable eQSL sending**, with your user name, your password and your QTH nickname, and **Enable PSK Reporter Spotting**, which publishes the stations you decode.

## Contest scoreboard

During a contest, JTDX-ON works out your score and sends it by itself to the Contest Online ScoreBoard ([contestonlinescore.com](https://contestonlinescore.com)), in the format contest loggers use. No contest logger is needed alongside. The window is in **File › Contest scoreboard...**.

### Setup

1. Create an account on the scoreboard site with your callsign.
2. Tick **Score the contest and send my score to the scoreboard**.
3. Fill in the three boxes of the table below.
4. Click **Send now** to check that the site accepts the posting. The **Score** box shows your total and the result of the last posting.

| Box | What to fill in |
| --- | --- |
| **Online scoreboard** | The address (the one offered is fine), your callsign, the site password and the sending interval (2 minutes by default). |
| **Contest** | The rules, the contest ID as the site knows it (for example `WW-DIGI`), the start and the end in UTC. |
| **My entry** | Callsign, locator, power (HIGH, LOW or QRP), assisted or not, club. |

### The scoring rules

| Rules | Points | Multipliers |
| --- | --- | --- |
| **WW Digi** | By the distance between the two locators | Grid fields (JO, IN…), counted on each band |
| **Other contest** | A fixed number of points per QSO, which you set | Your choice: none, DXCC countries, grid fields or grid squares (JO20), on each band or not |

Only QSOs logged between the start and the end of the contest are counted. Dupes do not count. The button **Clear the contest QSOs...** resets the count before a new contest.

Three limits:

- JTDX-ON sends your score but does not show the ranking: look at it on the site.
- The site password is stored in clear text in the settings file.
- The score worked out is indicative. The official score is the one the organiser works out from your log.

## Receive: maximum sensitivity

The menu **Decode › Maximum RX sensitivity** sets every decoder option to its most sensitive value in one click. These are also the settings of a fresh installation. The decoder is the JTDX one: this preset does not make it more sensitive than JTDX set the same way by hand.

| Option of the Decode menu | Value chosen |
| --- | --- |
| FT8 decoding › decoding cycles | 3 |
| FT8 decoding › SWL decoding cycles | 3 |
| FT8 decoding › QSO RX freq sensitivity | high |
| FT8 decoding › decoder sensitivity | use subpass |
| FT8 decoding › wideband DX Call search | on |
| FT4 decoding | deep |
| FT8 threads | Auto |

The preset also switches on hinted decoding ("Hint") and raises the candidate list to 100.

The price is a longer decode and a few more false decodes. Watch the **Lag** value shown above the decodes: if it stays above 0.4, the PC cannot keep up, and fewer decoding cycles should be chosen.

Sensitivity depends first on the audio that reaches the program:

- leave the **RX** slider at 0: lowering it does not improve the signal-to-noise ratio;
- on the rig, switch off the noise reduction and the automatic notch, and keep a wide filter (about 3 kHz);
- set the AGC to slow, or switch it off if the rig allows.

## Hamlib: update by button

Hamlib is the library that controls the rig over CAT. Under Windows, two buttons in **Settings › Radio** replace it without reinstalling JTDX-ON, to benefit from a newly supported rig or from a fix.

| Button | Effect |
| --- | --- |
| **Update Hamlib** | Downloads the latest Hamlib 4.7 library published by the Hamlib project and installs it. The original library is kept aside. |
| **Revert Hamlib update** | Puts back the library shipped with JTDX-ON. |

In both cases, close and restart JTDX-ON for the change to take effect. If a rig that worked no longer answers after an update, revert it.

JTDX-ON uses the 4.7 series of Hamlib. Version 5 is not compatible: replacing the file by hand with a Hamlib 5 library does not work. Under Linux, Hamlib is built into the package and is updated with JTDX-ON; these two buttons are not shown there.

## Troubleshooting

Most failures come from the link to the rig. The Hamlib error message tells at which step it fails: click **Show Details...** in the error window to read it.

### Link to the rig

| What you see | Likely cause | What to do |
| --- | --- | --- |
| "Invalid configuration while opening connection to rig" | Windows refuses the serial settings: wrong port, or hardware handshake not accepted | Choose the right COM port ("Enhanced" for a Yaesu on USB) and set **Handshake** to **None** |
| "Communication timed out" | The port opens but the rig does not answer: different speed, wrong port, rig switched off | Set the same speed as in the rig's CAT menu, check the port, restart the rig |
| "IO error" while getting or setting the frequency | The link was interrupted, or the rig stayed in transmit | Put the rig back in receive, switch it off and on, then restart JTDX-ON |
| "Protocol error" after about a minute | Two programs talk to the rig at the same time (shared port) | Let only one program control the rig |
| **Test CAT** stays without colour | The program is waiting for the rig | Wait 20 seconds; otherwise click **Cancel**, check the handshake and try again |
| The rig stays in transmit after **Test PTT** | The button is a switch | Click a second time. If it stays stuck, switch the rig off and prefer PTT by **RTS** on the interface port |
| JTDX-ON closes without a message at start-up | The CAT port is already held by another program (known defect) | Close the other program, or start with another profile: `jtdx.exe -r test` |

### Decoding and display

| What you see | Likely cause | What to do |
| --- | --- | --- |
| No decodes, level indicator at 0 dB | No audio is arriving | Choose the right **Input** in **Settings › Audio** |
| No decodes, but audio and signals are visible | PC clock is off | Synchronise the PC time over the Internet |
| Every station shown as new | The log is not found | Put `wsjtx_log.adi` directly in the data folder |
| The settings were gone after a restart | Window closed without **OK**, program stopped abruptly, or another profile open | Confirm with **OK**, close JTDX-ON normally, check the profile name in the title |

### Network

| What you see | Likely cause | What to do |
| --- | --- | --- |
| DX Cluster: "Can not connect" | Wrong address or port, or cluster down | Check `NAME host:port` in **Settings › Reporting** |
| DX Cluster: repeated disconnections | Another program is connected with the same callsign | Use a login with another suffix, for example `-7` |
| SWISSLOG Web: "The key is refused" | Key copied wrongly or replaced | Create a new key in SWISSLOG Web and paste it |
| SWISSLOG Web: QSOs stay waiting | No Internet or server unreachable | They go out by themselves as soon as the server answers |
| "The QSO could not be sent to the TCP server" | **Enable sending to TCP server** is ticked and no program listens on that port | Untick the box in **Settings › Reporting**, or start the logger that listens on that port. The QSO is in the JTDX-ON log in any case |
| "Couldn't check for updates: HTTP 404" | Version older than 1.0.0-rc7 | Install the latest version by hand |
| Linux: serial port not accessible | User not in the `dialout` group | `sudo usermod -aG dialout $USER`, then log in again |

### Reporting a crash

Under Windows, the Event Viewer keeps a trace of a crash. Open it (Windows key + R, then `eventvwr`), go to **Windows Logs › Application** and open the latest "Error" line whose source is "Application Error". The line "Faulting module name" tells where to look: attach it to your report, with the version number and the rig model.

From version 1.20 on, JTDX-ON also writes a report itself when it stops on an error. A window tells where the file is: `JTDX-ON-crash.txt`, in the data folder (**File › Open log directory**). Attach this file to your report. The decoder (`jtdxonjt9.exe`) is stopped by Windows together with the program, even after a crash: it no longer stays behind in the Task Manager.

## Help menu and links

The **Help** menu opens this guide from inside the program, without an Internet connection, with the F1 key. The guide is shown in French when the program is in French, in English otherwise. In JTTY mode the F1 to F8 keys send the macros: open the guide from the menu then.

| Help menu entry | Key | What it opens |
| --- | --- | --- |
| **JTDX-ON user guide** | F1 | This guide, in a window of the program, with a search box |
| **JTDX-ON on GitHub (downloads and news)** |  | The versions page, in the browser |
| **JTDX Web site**, **JTDX forum** |  | The site and the forum of the original JTDX project |
| **Download Samples ...** |  | Sample audio files to decode |
| **Keyboard shortcuts** | F3 | The list of shortcuts |
| **Special mouse commands** | F5 | The special clicks on the waterfall and the decodes |
| **Short list of add-on prefixes and suffixes** |  | The prefixes and suffixes accepted in compound callsigns |
| **Check for Updates...** |  | An immediate check for a new version |
| **About JTDX-ON** | Ctrl+F1 | The version number and the authors |

### Links

| What | Address |
| --- | --- |
| Downloads | [github.com/on6dp/jtdx-on/releases](https://github.com/on6dp/jtdx-on/releases) |
| Source code and presentation | [github.com/on6dp/jtdx-on](https://github.com/on6dp/jtdx-on) |
| This guide online | [docs/GUIDE.en.md](https://github.com/on6dp/jtdx-on/blob/jtdx-on/docs/GUIDE.en.md) |
| The guide in French | [docs/GUIDE.fr.md](https://github.com/on6dp/jtdx-on/blob/jtdx-on/docs/GUIDE.fr.md) |
| Detailed description of what JTDX-VU brought | [docs/README-JTDX-VU.md](https://github.com/on6dp/jtdx-on/blob/jtdx-on/docs/README-JTDX-VU.md) |

### Reporting a problem

Report a problem to ON6DP, giving the version number (in the window title), the rig model, what you were doing and the exact error message. A screenshot of the window concerned saves time.

### Licence

JTDX-ON is free software under the GNU GPL version 3, like JTDX, JTDX-VU and WSJT-X from which it derives. The authors of each part are named in **Help › About JTDX-ON**.
