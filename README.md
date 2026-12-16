# JTDX-ON

**English** · [Français](#français)

### ⬇ [Download JTDX-ON / Télécharger JTDX-ON](https://github.com/on6dp/jtdx-on/releases)

**JTDX-ON** is a build of JTDX for Windows 10 / 11 and Linux (64-bit) put together by Paul, **ON6DP**.
It starts from [JTDX-VU](https://github.com/vu2cpl/jtdx-vu) by Manoj, VU2CPL, itself based on
JTDX 2.2.159, and adds a DX cluster window, a second FT8 answer signal, SuperFox decoding and a few
practical tools.

**User guide:** [English](docs/GUIDE.en.md) · [français](docs/GUIDE.fr.md). The same guide opens
inside the program with F1 (Help menu), in French or in English.

> **Status: test versions (release candidates).** The JTDX-ON additions compile and are being tried on the air.
> They have not yet been proven by long use. Keep your usual JTDX installed alongside: JTDX-ON does
> not change it.

## What JTDX-ON adds

- **DX cluster window** (View → DX Cluster...). It stays connected to the chosen cluster and lists the
  spots as they arrive. Check boxes filter by mode: FT8, FT4, FT2, CW, SSB, RTTY, other. A click on an
  FT8 / FT4 / FT2 spot switches mode and frequency; a click on a CW, SSB or RTTY spot sets the rig's
  frequency and mode and switches "Enable Tx" off. A separate QO-100 box shows or hides the spots of
  the QO-100 satellite, whatever their mode.
- **Spots sent to a DX cluster** instead of DXSummit (Settings → Reporting). A list of clusters is
  offered (ON0DXC, OP0P, VE7CC-1, W3LPL...), or type your own as `NAME host:port`.
- **Answer 2 callers at once in FT8** (AutoSeq menu). When two stations call in the same period, the
  second one gets its standard messages on a second signal, 60 Hz higher. Each signal then goes out at
  half amplitude (about 6 dB less). Off by default.
- **Maximum RX sensitivity** (Decode menu). One click sets every decoder option to its most sensitive
  value; these are also the settings of a new installation.
- **Hamlib update** (Settings → Radio). Two buttons: download the Hamlib project's latest 4.7 library,
  or go back to the one shipped with the program.
- **Super Hound: SuperFox decoding** (SuperFox button, or DXpedition menu). In FT8 the SuperFox signal
  of a DXpedition is decoded by WSJT-X's own decoder, built as a separate program, and its messages
  are shown as ordinary FT8 decodes. The Fox's signature is not verified, and JTDX-ON does not
  transmit as Fox or SuperFox.
- **QSOs sent to SWISSLOG Web** (File → SWISSLOG Web...). Each logged QSO is posted with your API
  key; QSOs made without Internet wait in a file and are sent again every minute.
- **Contest scoreboard** (File → Contest scoreboard...). JTDX-ON scores the contest (WW Digi rules or
  your own) and posts the score to the Contest Online ScoreBoard every few minutes.
- **Internet time check** (File → Internet time check...). At start and every 15 minutes the PC clock is
  compared with Internet time; when it is more than 0.1 s off, the time JTDX-ON works with is
  corrected (the PC clock itself is not changed) and the status bar says so.
- **User guide in the program** (Help → JTDX-ON user guide, F1), shown without Internet.
- **Linux package** (.deb) for Ubuntu 22.04+, Debian 12+ and Mint 21+.
- **Windows installer** with desktop and Start menu shortcuts, no administrator rights needed.
- **Settings and log taken over** from your JTDX at first start (folder `AppData\Local\JTDX`); nothing
  is changed in that original folder.

## What JTDX-ON inherits from JTDX-VU

The **FT2** and **JTTY** modes, Club Log DXCC status and alerts, DXCC country and US state display,
band buttons, FlexRadio and TCI support, and many other improvements. All of this is VU2CPL's work;
the full description is in [docs/README-JTDX-VU.md](docs/README-JTDX-VU.md).

## Download and install

Published versions are in [Releases](https://github.com/on6dp/jtdx-on/releases).

Between versions, test builds are in the [Actions](https://github.com/on6dp/jtdx-on/actions) tab: open
the latest successful "windows" run, then download **JTDX-ON-windows-x64** from the *Artifacts*
section (you must be signed in to GitHub).

The files offered:

- `JTDX-ON-<version>-windows-x64-setup.exe`: the installer. Windows may show "unknown publisher"
  because the program is not signed: *More info* → *Run anyway*.
- `JTDX-ON-<version>-windows-x64.zip`: the version without installation. Unzip it into a folder and
  run `bin\jtdx.exe`.

Settings and log are in `C:\Users\<you>\AppData\Local\JTDX-ON`. The log file `wsjtx_log.adi` must be
directly in that folder, not in the `save` subfolder.

### Linux (Ubuntu / Debian / Mint, 64-bit PC)

From 1.0.0-rc5 there is a package `JTDX-ON-<version>-linux-amd64.deb` on the Releases page, for
Ubuntu 22.04 or newer, Debian 12 or newer and Linux Mint 21 or newer. In a terminal, in the folder of
the download:

    sudo apt install ./JTDX-ON-<version>-linux-amd64.deb

Then start **JTDX-ON** from the applications menu, or type `jtdx`. For the CAT serial port, add
yourself once to the `dialout` group (`sudo usermod -aG dialout $USER`, then log out and in).
Settings and log are in `~/.local/share/JTDX-ON` and `~/.config/JTDX-ON.ini`. Hamlib 4.7 is built
in. The package is installed and started automatically on each of these systems when it is built, but
it has not been used on the air yet: reports are welcome.

## Building

The Windows build is done by GitHub Actions (`.github/workflows/windows.yml`) with MSYS2 UCRT64, Qt 5,
gfortran and Hamlib 4.7; the installer is made by Inno Setup (`jtdx-on.iss`). The Linux package is
built the same way (`.github/workflows/linux.yml`, Ubuntu 22.04, Hamlib linked statically). The macOS
build described in the JTDX-VU documentation has not been carried over or tested for JTDX-ON.

## Credits and licence

- **JTDX-ON**: Paul, ON6DP.
- **JTDX-VU**: Manoj Ramawarrier, VU2CPL — [vu2cpl/jtdx-vu](https://github.com/vu2cpl/jtdx-vu).
- **JTDX**: Igor Chernikov UA3DJY, Arvo Järve ES1JA and the HF community —
  [jtdx-project/jtdx](https://github.com/jtdx-project/jtdx).
- **WSJT-X**: Joe Taylor K1JT, Bill Somerville G4WJS, Steve Franke K9AN, Nico Palermo IV3NWV and the
  WSJT-X team. The JTTY mode comes from WSJT-X 3.2.

Licence: GNU GPL v3 (file `COPYING`). The original JTDX `README` and `INSTALL` files are kept
unchanged.

---

# Français

[English](#jtdx-on) · **Français**

**JTDX-ON** est une version de JTDX préparée par Paul, **ON6DP**, pour Windows 10 / 11 et Linux (64 bits).
Elle part de [JTDX-VU](https://github.com/vu2cpl/jtdx-vu) de Manoj, VU2CPL, lui-même dérivé de
JTDX 2.2.159, et y ajoute une fenêtre DXCluster, une double réponse en FT8, le décodage SuperFox et
quelques outils pratiques.

**Guide d'utilisation :** [français](docs/GUIDE.fr.md) · [English](docs/GUIDE.en.md). Le même guide
s'ouvre dans le programme par la touche F1 (menu Aide), en français ou en anglais.

> **État : versions de test (« rc »).** Les nouveautés de JTDX-ON compilent et sont en cours d'essai
> sur l'air. Elles n'ont pas encore été validées par un usage prolongé. Gardez votre JTDX habituel
> installé à côté : JTDX-ON ne le modifie pas.

## Ce que JTDX-ON ajoute

- **Fenêtre DXCluster** (menu Voir → DXCluster...). Elle reste connectée au cluster choisi et affiche
  les spots en direct. Des cases à cocher filtrent par mode : FT8, FT4, FT2, CW, SSB, RTTY, autres.
  Un clic sur un spot FT8 / FT4 / FT2 change le mode et la fréquence ; un clic sur un spot CW, SSB ou
  RTTY règle la fréquence et le mode du TRX et coupe « Enable Tx ». Une case QO-100 à part affiche ou
  cache les spots du satellite QO-100, quel que soit leur mode.
- **Envoi de spots au DXCluster** à la place de DXSummit (Réglages → Report). Liste de clusters
  proposée (ON0DXC, OP0P, VE7CC-1, W3LPL...), ou saisie libre sous la forme `NOM hôte:port`.
- **Réponse à 2 stations à la fois en FT8** (menu Sequ. Auto). Quand deux stations appellent dans la
  même période, la seconde reçoit ses messages standard sur un second signal, 60 Hz plus haut. Chaque
  signal sort alors à demi-amplitude (environ 6 dB de moins). Désactivé par défaut.
- **Sensibilité RX maximale** (menu Décodage). Un clic règle toutes les options du décodeur sur leur
  valeur la plus sensible ; ce sont aussi les réglages d'une nouvelle installation.
- **Mise à jour de Hamlib** (Réglages → Trx). Deux boutons : télécharger la dernière bibliothèque
  Hamlib 4.7 du projet Hamlib, ou revenir à celle livrée avec le programme.
- **Super Hound : décodage SuperFox** (bouton SuperFox, ou menu Expédition DX). En FT8, le signal
  SuperFox d'une DXpédition est décodé par le décodeur de WSJT-X, livré comme programme séparé, et ses
  messages s'affichent comme des décodages FT8 ordinaires. La signature du Fox n'est pas vérifiée, et
  JTDX-ON n'émet ni en Fox ni en SuperFox.
- **Envoi des QSO à SWISSLOG Web** (Dossier → SWISSLOG Web...). Chaque QSO enregistré est envoyé avec
  votre clé d'API ; sans Internet, les QSO attendent dans un fichier et sont renvoyés chaque minute.
- **Score Board de contest** (Dossier → Score Board de contest...). JTDX-ON calcule le score (règles
  WW Digi ou les vôtres) et l'envoie au Contest Online ScoreBoard toutes les quelques minutes.
- **Contrôle de l'heure par Internet** (Dossier → Contrôle de l'heure par Internet...). Au démarrage
  et toutes les 15 minutes, l'horloge du PC est comparée à l'heure d'Internet ; si elle s'écarte de
  plus de 0,1 s, l'heure utilisée par JTDX-ON est corrigée (l'horloge du PC n'est pas modifiée) et la
  barre d'état l'indique.
- **Guide d'utilisation dans le programme** (Aide → Guide d'utilisation de JTDX-ON, F1), sans Internet.
- **Paquet Linux** (.deb) pour Ubuntu 22.04+, Debian 12+ et Mint 21+.
- **Installateur Windows** avec raccourcis sur le bureau et dans le menu Démarrer, sans droits
  administrateur.
- **Reprise des réglages et du log** de votre JTDX au premier lancement (dossier
  `AppData\Local\JTDX`), sans rien modifier dans ce dossier d'origine.

## Ce que JTDX-ON a hérité de JTDX-VU

Les modes **FT2** et **JTTY**, le statut DXCC Club Log et ses alertes, l'affichage du pays DXCC et de
l'État américain, les boutons de bande, la prise en charge FlexRadio et TCI, et beaucoup d'autres
améliorations. Tout cela est le travail de VU2CPL ; la description complète (en anglais) est dans
[docs/README-JTDX-VU.md](docs/README-JTDX-VU.md).

## Télécharger et installer

Les versions publiées sont dans [Releases](https://github.com/on6dp/jtdx-on/releases).

Entre deux versions, les compilations de test se trouvent dans l'onglet
[Actions](https://github.com/on6dp/jtdx-on/actions) : ouvrez la dernière compilation « windows » réussie,
puis téléchargez **JTDX-ON-windows-x64** dans la section *Artifacts* (il faut être connecté à GitHub).

Les fichiers proposés :

- `JTDX-ON-<version>-windows-x64-setup.exe` : l'installateur. Windows peut afficher « éditeur
  inconnu » car le programme n'est pas signé : *Informations complémentaires* → *Exécuter quand même*.
- `JTDX-ON-<version>-windows-x64.zip` : la version sans installation. Décompressez-la dans un dossier
  et lancez `bin\jtdx.exe`.

Les réglages et le log sont dans `C:\Users\<vous>\AppData\Local\JTDX-ON`. Le fichier de log
`wsjtx_log.adi` doit se trouver directement dans ce dossier, pas dans le sous-dossier `save`.

### Linux (Ubuntu / Debian / Mint, PC 64 bits)

À partir de la 1.0.0-rc5, la page Releases propose un paquet `JTDX-ON-<version>-linux-amd64.deb`,
pour Ubuntu 22.04 ou plus récent, Debian 12 ou plus récent et Linux Mint 21 ou plus récent. Dans un
terminal, dans le dossier du téléchargement :

    sudo apt install ./JTDX-ON-<version>-linux-amd64.deb

Lancez ensuite **JTDX-ON** depuis le menu des applications, ou tapez `jtdx`. Pour le port série du
CAT, ajoutez-vous une fois au groupe `dialout` (`sudo usermod -aG dialout $USER`, puis fermez et
rouvrez la session). Réglages et log sont dans `~/.local/share/JTDX-ON` et `~/.config/JTDX-ON.ini`.
Hamlib 4.7 est intégré. À chaque fabrication, le paquet est installé et démarré automatiquement sur
chacun de ces systèmes, mais il n'a pas encore servi sur l'air : les retours sont bienvenus.

## Compiler

La compilation Windows est faite par GitHub Actions (`.github/workflows/windows.yml`) avec MSYS2
UCRT64, Qt 5, gfortran et Hamlib 4.7 ; l'installateur est produit par Inno Setup (`jtdx-on.iss`).
Le paquet Linux est fabriqué de la même façon (`.github/workflows/linux.yml`, Ubuntu 22.04, Hamlib
lié statiquement). La compilation macOS décrite dans la documentation de JTDX-VU n'a pas été reprise
ni testée pour JTDX-ON.

## Crédits et licence

- **JTDX-ON** : Paul, ON6DP.
- **JTDX-VU** : Manoj Ramawarrier, VU2CPL — [vu2cpl/jtdx-vu](https://github.com/vu2cpl/jtdx-vu).
- **JTDX** : Igor Chernikov UA3DJY, Arvo Järve ES1JA et la communauté HF —
  [jtdx-project/jtdx](https://github.com/jtdx-project/jtdx).
- **WSJT-X** : Joe Taylor K1JT, Bill Somerville G4WJS, Steve Franke K9AN, Nico Palermo IV3NWV et
  l'équipe WSJT-X. Le mode JTTY vient de WSJT-X 3.2.

Licence : GNU GPL v3 (fichier `COPYING`). Les fichiers `README` et `INSTALL` d'origine de JTDX sont
conservés sans modification.
