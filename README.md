# JTDX-ON

**JTDX-ON** est une version de JTDX préparée par Paul, **ON6DP**, pour Windows 10 / 11 (64 bits).
Elle part de [JTDX-VU](https://github.com/vu2cpl/jtdx-vu) de Manoj, VU2CPL, lui-même dérivé de
JTDX 2.2.159, et y ajoute une fenêtre DXCluster, une double réponse en FT8 et quelques outils pratiques.

*JTDX-ON is a Windows build of JTDX by ON6DP, based on JTDX-VU by VU2CPL (itself based on JTDX 2.2.159).
It adds a DX cluster window, a second FT8 answer signal, a maximum-sensitivity preset and a Hamlib
updater. This page is in French; the inherited features are documented in English in
[docs/README-JTDX-VU.md](docs/README-JTDX-VU.md).*

> **État : version de test (1.0.0-rc1).** Les nouveautés de JTDX-ON compilent et sont en cours d'essai
> sur l'air. Elles n'ont pas encore été validées par un usage prolongé. Gardez votre JTDX habituel
> installé à côté : JTDX-ON ne le modifie pas.

## Ce que JTDX-ON ajoute

- **Fenêtre DXCluster** (menu Voir → DXCluster...). Elle reste connectée au cluster choisi et affiche
  les spots en direct. Des cases à cocher filtrent par mode : FT8, FT4, FT2, CW, SSB, RTTY, autres.
  Un clic sur un spot FT8 / FT4 / FT2 change le mode et la fréquence ; un clic sur un spot CW, SSB ou
  RTTY règle la fréquence et le mode du TRX et coupe « Enable Tx ».
- **Envoi de spots au DXCluster** à la place de DXSummit (Paramètres → Rapports). Liste de clusters
  proposée (ON0DXC, OP0P, VE7CC-1, W3LPL...), ou saisie libre sous la forme `NOM hôte:port`.
- **Réponse à 2 stations à la fois en FT8** (menu Sequ. Auto). Quand deux stations appellent dans la
  même période, la seconde reçoit ses messages standard sur un second signal, 60 Hz plus haut. Chaque
  signal sort alors à demi-amplitude (environ 6 dB de moins). Désactivé par défaut.
- **Sensibilité RX maximale** (menu Décodage). Un clic règle toutes les options du décodeur sur leur
  valeur la plus sensible ; ce sont aussi les réglages d'une nouvelle installation.
- **Mise à jour de Hamlib** (Paramètres → Radio). Deux boutons : télécharger la dernière bibliothèque
  Hamlib 4.7 du projet Hamlib, ou revenir à celle livrée avec le programme.
- **Installateur Windows** avec raccourcis sur le bureau et dans le menu Démarrer, sans droits
  administrateur.
- **Reprise des réglages et du log** de votre JTDX au premier lancement (dossier
  `AppData\Local\JTDX`), sans rien modifier dans ce dossier d'origine.

## Ce que JTDX-ON a hérité de JTDX-VU

Les modes **FT2** et **JTTY**, le statut DXCC Club Log et ses alertes, l'affichage du pays DXCC et de
l'État américain, les boutons de bande, la prise en charge FlexRadio et TCI, et beaucoup d'autres
améliorations. Tout cela est le travail de VU2CPL ; la description complète est dans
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

## Compiler

La compilation Windows est faite par GitHub Actions (`.github/workflows/windows.yml`) avec MSYS2
UCRT64, Qt 5, gfortran et Hamlib 4.7 ; l'installateur est produit par Inno Setup (`jtdx-on.iss`).
Les compilations macOS et Linux décrites dans la documentation de JTDX-VU n'ont pas été reprises ni
testées pour JTDX-ON.

## Crédits et licence

- **JTDX-ON** : Paul, ON6DP.
- **JTDX-VU** : Manoj Ramawarrier, VU2CPL — [vu2cpl/jtdx-vu](https://github.com/vu2cpl/jtdx-vu).
- **JTDX** : Igor Chernikov UA3DJY, Arvo Järve ES1JA et la communauté HF —
  [jtdx-project/jtdx](https://github.com/jtdx-project/jtdx).
- **WSJT-X** : Joe Taylor K1JT, Bill Somerville G4WJS, Steve Franke K9AN, Nico Palermo IV3NWV et
  l'équipe WSJT-X. Le mode JTTY vient de WSJT-X 3.2.

Licence : GNU GPL v3 (fichier `COPYING`). Les fichiers `README` et `INSTALL` d'origine de JTDX sont
conservés sans modification.
