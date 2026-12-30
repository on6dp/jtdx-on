# Guide d'utilisation de JTDX-ON

Version 1.20 · 31 décembre 2026 · ON6DP

Ce guide s'ouvre aussi dans JTDX-ON par la touche F1 (menu Aide).

## Présentation

JTDX-ON est un programme de trafic en modes numériques à signaux faibles (FT8, FT4, FT2, JTTY et les autres modes de JTDX), pour Windows et Linux. Il est assemblé par Paul, ON6DP, et se télécharge sur [github.com/on6dp/jtdx-on](https://github.com/on6dp/jtdx-on/releases).

Il part de JTDX-VU de Manoj, VU2CPL, lui-même construit sur JTDX 2.2.159 (UA3DJY et ES1JA) et sur WSJT-X (K1JT et le groupe WSJT). Tout ce que fait JTDX s'y retrouve. Ce guide décrit surtout ce qui s'y ajoute, dans sa version 1.20.

Ce que JTDX-ON ajoute lui-même :

- une fenêtre DX Cluster qui reçoit les spots, avec clic pour changer de fréquence ;
- l'envoi de vos spots vers le DX Cluster de votre choix ;
- la réponse à deux stations à la fois en FT8 ;
- le décodage SuperFox des DXpéditions (mode Super Hound) ;
- l'envoi direct des QSO à SWISSLOG Web ;
- l'envoi du score de contest à un Score Board en ligne ;
- un préréglage de sensibilité maximale en réception ;
- la mise à jour de Hamlib par un bouton ;
- un installateur Windows et un paquet Linux.

Ce qu'il reprend de JTDX-VU : les modes FT2 et JTTY, les boutons de bandes, le trafic par le satellite QO-100, les profils, les alertes Club Log, l'affichage du pays DXCC et de l'État américain, le pilotage FlexRadio et TCI.

Les versions publiées sont des versions de test, numérotées « rc ». Les ajouts de JTDX-ON sont essayés sur l'air mais pas encore éprouvés par un long usage. Gardez votre JTDX habituel installé à côté : JTDX-ON ne le modifie pas.

## Installation et mise à jour

Toutes les versions sont sur la page [Releases](https://github.com/on6dp/jtdx-on/releases) du dépôt. Chaque version propose trois fichiers.

| Fichier | Pour quel système | Comment l'installer |
| --- | --- | --- |
| `JTDX-ON-<version>-windows-x64-setup.exe` | Windows 10 / 11, 64 bits | Lancer l'installateur |
| `JTDX-ON-<version>-windows-x64.zip` | Windows, sans installation | Décompresser dans un dossier, lancer `bin\jtdx.exe` |
| `JTDX-ON-<version>-linux-amd64.deb` | Ubuntu 22.04+, Debian 12+, Mint 21+ (PC 64 bits) | `sudo apt install ./JTDX-ON-<version>-linux-amd64.deb` |

### Windows

L'installateur ne demande pas les droits d'administrateur. Il installe le programme dans `%LOCALAPPDATA%\Programs\JTDX-ON`, l'ajoute au menu Démarrer et propose une icône sur le Bureau. Il est en français, en anglais et en néerlandais.

Windows peut afficher « éditeur inconnu », car le programme n'est pas signé. Cliquez **Informations complémentaires**, puis **Exécuter quand même**.

### Linux

Après l'installation du paquet, lancez **JTDX-ON** depuis le menu des applications ou tapez `jtdx` dans un terminal. Pour utiliser le port série du CAT, ajoutez-vous une fois au groupe `dialout`, puis fermez et rouvrez la session :

```
sudo usermod -aG dialout $USER
```

Hamlib 4.7 est intégré au paquet. Le paquet est installé et démarré automatiquement sur Ubuntu 22.04 et 24.04 et sur Debian 12 et 13 à chaque fabrication, mais il a encore peu servi sur l'air.

### Où sont les réglages et le log

| Système | Réglages | Log et données |
| --- | --- | --- |
| Windows | `C:\Users\<vous>\AppData\Local\JTDX-ON\JTDX-ON.ini` | `C:\Users\<vous>\AppData\Local\JTDX-ON` |
| Linux | `~/.config/JTDX-ON.ini` | `~/.local/share/JTDX-ON` |

Le menu **Dossier › Ouvrir le répertoire des logs** ouvre ce dossier. Le fichier de log `wsjtx_log.adi` doit se trouver directement dedans, pas dans le sous-dossier `save`. Sans lui, toutes les stations s'affichent comme nouvelles.

Au premier démarrage, JTDX-ON reprend les réglages et le log de votre JTDX (dossier `AppData\Local\JTDX`). Le dossier d'origine n'est pas modifié.

### Mettre à jour

1. Fermez JTDX-ON.
2. Téléchargez la nouvelle version et installez-la par-dessus l'ancienne, dans le même dossier.
3. Relancez : le titre de la fenêtre indique le numéro de version.

Vos réglages et votre log sont conservés. JTDX-ON vérifie une fois par jour si une version plus récente existe et vous la propose. Tant qu'une version plus récente est publiée, un bouton vert **Nouvelle version …** reste affiché à droite de la barre de menus : un clic montre les nouveautés et le bouton de téléchargement. **Aide › Rechercher les mises à jour…** fait cette vérification à la demande.

### Plusieurs configurations : les profils

Un profil est un jeu complet de réglages, avec son propre log : un par poste, ou un pour le QO-100. Le menu **Profil › Nouveau profil à partir de l'actuel…** copie les réglages en cours sous un nouveau nom. Choisir un autre profil dans ce menu redémarre le programme, et le titre de la fenêtre devient « JTDX-ON - nom ».

Un lancement normal rouvre le dernier profil utilisé. La ligne de commande `jtdx.exe -r nom` ouvre directement le profil « nom ».

## Premier réglage

Tout se règle dans **Dossier › Réglages…** (touche F2). Quatre réglages suffisent pour décoder et émettre : l'indicatif, le locator, la liaison avec le poste et le son.

### Indicatif et locator

Onglet **Général**, cadre **Détails de la Station** : remplissez **Mon indicatif** et **Mon Locator**.

### Liaison avec le poste : onglet Trx

| Réglage | Que mettre |
| --- | --- |
| **Trx** | Le modèle du poste |
| **Serial Port** | Le port COM du CAT |
| **Vitesse de transmission** | Exactement celle réglée dans le menu CAT du poste |
| **Bits de données**, **Stop Bits** | « Default » convient à la plupart des postes |
| **Poignée de main** | **Aucune**, sauf si le poste utilise le contrôle de flux RTS |
| **méthode PTT** | **CAT**, ou **RTS** / **DTR** sur le port de l'interface |
| **Mode** | **Données/Pkt** |
| **Mode Split** | **Faux** (« Fake It ») |

Cliquez **Test CAT** : le bouton passe au vert quand le poste répond, au rouge sinon. Le test peut prendre une vingtaine de secondes. Cliquez ensuite **OK** pour enregistrer.

**Test PTT** est un interrupteur : un premier clic passe le poste en émission, un second le ramène en réception. Faites cet essai à puissance réduite.

Trois points évitent la plupart des pannes :

- **Un port, un programme.** Deux logiciels ne peuvent pas ouvrir le même port COM. Fermez tout autre programme qui pilote le poste.
- **Postes Yaesu en USB.** Le poste crée deux ports COM. Le CAT est sur celui que le Gestionnaire de périphériques nomme « Enhanced COM Port ». L'autre, « Standard », ne sert qu'au PTT par RTS ou DTR.
- **« Default » n'est pas « Aucune ».** Pour certains postes, la poignée de main par défaut est le contrôle de flux matériel. Si le menu du poste a le RTS du CAT désactivé, choisissez **Aucune**.

### Son : onglet Audio

Dans le cadre **Carte Son**, choisissez en **Entrée** et en **Sortie** la carte son reliée au poste. Pour un poste à carte son intégrée, elle s'appelle en général « USB Audio CODEC ».

Dans la fenêtre principale, l'indicateur de niveau en bas à droite doit réagir au bruit de bande. S'il reste à 0 dB, aucun son n'arrive : vérifiez l'entrée choisie. Les deux curseurs en haut à droite règlent le niveau du son émis (**TX**) et le gain du son reçu (**RX**) ; laissez **RX** à 0.

### Heure du PC

L'horloge du PC doit être exacte à moins d'une seconde, sinon rien ne se décode. La colonne **DT** des décodages montre l'écart : s'il dépasse une seconde pour toutes les stations, synchronisez l'horloge du PC par Internet.

JTDX-ON compare lui-même l'horloge du PC à l'heure d'Internet, au démarrage puis toutes les 15 minutes. Le résultat s'affiche en bas à droite de la fenêtre :

| Affichage | Signification |
| --- | --- |
| **Heure OK** | L'horloge du PC est juste à moins de 0,1 s. |
| **Heure corrigée** (jaune) | L'horloge du PC est décalée : JTDX-ON a corrigé l'heure avec laquelle il travaille. |
| **Heure fausse** (orange) | L'horloge du PC est décalée et rien n'est corrigé : correction décochée, ou écart de plus d'une heure. |
| **Heure ?** | Aucun serveur de temps n'a répondu : pas d'Internet, ou port UDP 123 bloqué. |

Le menu **Dossier › Contrôle de l'heure par Internet…** permet de couper ce contrôle ou la correction, et de lancer un contrôle tout de suite. L'horloge de Windows elle-même n'est jamais modifiée : les autres programmes ont toujours besoin de la synchronisation de l'heure de Windows ou d'un programme prévu pour cela. Le bouton **Sync** (FT8) reste disponible : il décale l'heure de JTDX-ON d'après les stations décodées, et un clic droit sur ce bouton annule ce décalage.

## La fenêtre principale

La fenêtre reprend celle de JTDX : les décodages à gauche, votre QSO à droite, les commandes au milieu et en bas. JTDX-ON y ajoute une rangée de boutons de bandes et quelques boutons.

| Zone | À quoi elle sert |
| --- | --- |
| Rangée de boutons en haut (160m … 6m, QO-100) | Un clic passe sur la fréquence de travail de cette bande pour le mode en cours. La bande active est en vert. |
| Case **New only** | N'affiche que les décodages qui reçoivent une couleur « nouveau » (nouveau DXCC, nouvelle bande…). |
| Volet **Activité de la bande** (gauche) | Tous les décodages : heure UTC, rapport en dB, écart de temps DT, fréquence audio, message, pays. |
| Volet **Frequence RX** (droite) | Les messages sur votre fréquence de réception et ceux qui contiennent votre indicatif. |
| **Indicatif DX**, **Locator DX** | La station que vous appelez. Un double-clic sur un décodage les remplit. |
| **TX … Hertz**, **RX … Hertz** | Vos fréquences audio d'émission et de réception dans la bande passante. |
| Curseurs **TX** et **RX** | Niveau du son émis et gain du son reçu (−20 à +20 dB, 0 = tel que reçu). |
| **Tx 1** à **Tx 6** | Les six messages standard du QSO. |
| Barre de progression RX / TX (bas) | L'avancement de la période, sur toute la largeur de la fenêtre : verte avec « RX » en réception, rouge avec « TX » en émission, avec les secondes écoulées. |
| Barre d'état (tout en bas) | Mode en cours, chien de garde d'émission (WD), contrôle de l'heure, messages du programme. |

### Les boutons de commande

| Bouton | Effet |
| --- | --- |
| **Marche TX** | Autorise l'émission à la prochaine période. |
| **Stop TX** | Coupe l'émission immédiatement. |
| **Enreg. Qso** | Enregistre le QSO dans le log. |
| **Effacer** | Clic gauche : vide le volet de gauche. Clic droit : vide le volet de droite. Double-clic : les deux. |
| **Effacer DX** | Vide l'indicatif et le locator DX. |
| **Monitor** | Lance ou arrête la réception. |
| **Tune HF** | Émet une porteuse pure pour régler l'antenne. |
| **TX Auto** | Un double-clic sur un indicatif autorise aussitôt l'émission. |
| **Seq. Auto** | Enchaîne tout seul les messages du QSO. Le chiffre sur le bouton est l'option choisie dans le menu Sequ. Auto. |
| **Auto CQ** | Après chaque QSO enregistré, relance le CQ ou répond au suivant, jusqu'à la limite de temps. |
| **1 QSO** | Arrête l'émission après le QSO en cours. |
| **AnsB4** | Répond aussi aux stations déjà contactées. |
| **Fox/Hound** | Mode Hound pour les DXpéditions. Vert quand il est actif. |
| **SuperFox** | Décodage SuperFox. Vert quand il est actif. |
| **Filtre**, **AGCc**, **Mode SWL**, **Décodage** | Aides au décodage de JTDX : filtre étroit sur votre fréquence, compensation de l'AGC, décodage renforcé, nouveau décodage de la dernière période. |

Les boutons de bandes à afficher se choisissent dans **Voir › Boutons de bandes et de modes…**. Les modes se changent par le menu **Mode** ; la même fenêtre permet d'afficher aussi des boutons de modes.

### Le clic droit sur un décodage

Un clic droit sur une ligne décodée propose trois actions :

- **Appeler … maintenant** : la station entre dans une file d'attente et Sequ. Auto l'appelle dès qu'elle est décodée de nouveau.
- **Mettre … en file (attendre son CQ)** : même chose, mais l'appel attend son prochain CQ ou la fin de son QSO.
- **Ignorer … (ne jamais répondre)** : Sequ. Auto ne répond plus jamais à cette station.

La file d'attente et la liste des stations ignorées s'affichent au-dessus du volet de droite. Un clic droit dessus retire une station.

## Les modes

Le mode se choisit dans le menu **Mode**. JTDX-ON garde tous les modes de JTDX (FT8, FT4, JT65, JT9, T10, WSPR-2) et y ajoute FT2 et JTTY, repris de JTDX-VU.

| Mode | Période | Usage | Particularité |
| --- | --- | --- | --- |
| FT8 | 15 s | Le mode le plus utilisé, DX et trafic courant | La double réponse et le SuperFox ne fonctionnent que dans ce mode |
| FT4 | 7,5 s | Contests et QSO rapides | Enregistré en ADIF comme MFSK / FT4 |
| FT2 | 3,75 s | QSO très rapides | Le protocole de FT4 à vitesse double |
| JTTY | Sans période | Dialogue au clavier, façon RTTY | Macros et saisie libre |

### FT8 et FT4

Un QSO se fait comme dans JTDX : double-clic sur une station qui lance appel, puis **Seq. Auto** enchaîne rapport, RR73 et 73. Avec **Marche TX** actif, l'émission part à la période suivante.

### FT2

FT2 utilise ses propres fréquences, reprises de MSHV : 14,084 MHz, 7,052 MHz et 21,144 MHz entre autres. Les boutons de bandes y mènent quand FT2 est le mode en cours. Pour avoir un bouton FT2, cochez-le dans la fenêtre Voir › Boutons de bandes et de modes.

### JTTY

JTTY est un mode clavier sans période fixe, porté depuis une version de test de WSJT-X 3.2. Quand il est choisi, la fenêtre change : les commandes propres aux modes FT disparaissent et un panneau de macros occupe le bas.

- **24 macros** en trois banques : F1 à F8, Maj+F1 à F8 et Alt+F1 à F8. Elles se modifient dans **Réglages › JTTY**.
- **Variables** dans les macros : `%M` votre indicatif, `%H` l'indicatif DX, `%RST` le report envoyé, `%N` le numéro de série, `%NAME` son prénom.
- **`%LOG`** dans une macro enregistre le QSO au moment où elle est envoyée.
- **Saisie anticipée** : une macro lancée pendant une émission part dès que la précédente est finie. Échap ou **Stop TX** vide la file.
- Un clic sur un indicatif dans les décodages ou dans la liste **Calls heard** le place dans Indicatif DX.

Les QSO JTTY sont enregistrés en ADIF comme MFSK / JTTY. Comme ce mode vient d'une version de test de WSJT-X, son format peut encore changer.

## DX Cluster

JTDX-ON se connecte à un DX Cluster de deux façons : une fenêtre qui affiche les spots reçus, et un bouton qui envoie vos propres spots. Les deux utilisent le cluster choisi dans **Réglages › Report**.

### Choisir le cluster

Dans **Réglages › Report**, cadre **Services de réseau** :

1. Cochez **Activer l'envoi au DXCluster**.
2. Choisissez un cluster dans la liste (OP0P, ON0DXC, VE7CC-1, W3LPL, NC7J, K1TTT, GB7MBC, DXFUN, AE5E), ou tapez le vôtre sous la forme `NOM hôte:port`. Sans numéro de port, le 7300 est utilisé.
3. Laissez la case d'identifiant vide pour vous connecter avec votre indicatif. Si un autre programme est déjà connecté à ce cluster avec votre indicatif, mettez un suffixe différent, par exemple `ON6DP-7`.

### La fenêtre des spots

Le menu **Voir › DXCluster…** ouvre la fenêtre. Cliquez **Connecter** : la ligne d'état indique « Connecté à … en tant que … ». Si la liaison tombe, JTDX-ON réessaie tout seul après 30 secondes.

| Élément | Rôle |
| --- | --- |
| Boutons **Modes :** Tous, FT8, FT4, FT2, SSB, CW, RTTY, JTTY, Autres | Choisissent les modes affichés (en bleu). **Tous** (en vert) = aucun filtre de mode. |
| Boutons **Bandes :** Toutes, 160 … 2, 70cm, 13cm | Choisissent les bandes affichées. Le compteur à droite donne « spots affichés / spots reçus ». |
| **DXCC**, **Continents**, **Zone CQ** | Préfixes ou pays (ex. `DL, F, !ON` ; `!` = exclure), continents AF … SA, zones CQ (ex. `14, 15-16`). Le bouton ✕ les efface. |
| Bouton **QO-100** | En vert : seulement les spots du satellite QO-100 (descente 10489,5 à 10490 MHz, ou montée 2400 à 2400,5 MHz), quel que soit leur mode. Choisir une autre bande l'éteint. |
| Bouton **❚❚** | Met la liste en pause ; les spots reçus entre-temps s'ajoutent à la reprise. |
| **Options** | **Plus récent en haut** (sinon en bas), **Couleurs** : fond rouge = nouveau DXCC, orange = nouvelle bande, bleu = nouveau mode sur cette bande (d'après le log de JTDX-ON). **✕ Tous les filtres** retire tous les filtres. |
| Colonnes GMT, DX de, QRG, Station DX, Mode, Commentaires, LoTW, Pays | Un spot par ligne. Au-dessus de chaque colonne, un champ de filtre (jokers `*` et `?`, plusieurs motifs séparés par des virgules, `!` devant = exclure ; vide = pas de filtre). **L** = utilisateur LoTW. Les 30 derniers spots du cluster sont demandés à la connexion, et la liste garde 500 lignes. |
| Bouton **Effacer** | Vide la liste. |

Un clic sur un spot accorde le poste dessus :

- **Spot FT8, FT4 ou FT2** : JTDX-ON change de mode et de bande, et place l'indicatif dans Indicatif DX.
- **Spot CW, SSB ou RTTY** : le poste passe sur la fréquence et dans le mode du spot, et **Marche TX** est coupé, pour ne pas émettre en FT8 sur cette fréquence.
- **Spot QO-100** : en FT8, FT4 ou FT2, JTDX-ON passe sur le canal QO-100. En CW ou SSB, le poste est accordé à travers la **FI du poste pour QO-100** (**Réglages › Fréquences**) : la FI se décale d'autant que le spot est éloigné de 10489,540 MHz. Sans FI indiquée, passez d'abord sur la bande QO-100.

Le mode d'un spot est lu dans son commentaire. Quand le commentaire ne le dit pas, il est déduit de la fréquence, d'après les fréquences de travail des modes FT et le plan de bandes de la Région 1. Cette déduction peut se tromper.

### Envoyer un spot

1. L'indicatif de la station doit être dans **Indicatif DX**.
2. Cliquez du bouton gauche sur le bouton **Indicatif DX** : le spot part, et le bouton affiche « Envoyé ».

Le spot contient la fréquence réelle de la station (fréquence du poste plus fréquence audio de réception), son indicatif et le mode. La case **Texte cluster** fait apparaître une ligne où ajouter votre propre texte ; `#D` y insère la distance, `#G` les deux locators et `#R` le rapport.

Si la fenêtre des spots est connectée, le spot passe par sa liaison. Sinon JTDX-ON ouvre une liaison le temps de l'envoi.

## Répondre à deux stations à la fois

En FT8, JTDX-ON peut mener deux QSO en parallèle quand deux stations vous appellent dans la même période. L'option est dans **Sequ. Auto › Répondre à 2 stations à la fois (FT8, second signal 60 Hz plus haut)**. Elle est désactivée par défaut.

La première station reçoit ses messages comme d'habitude. La seconde reçoit les siens sur un second signal, 60 Hz au-dessus du premier (60 Hz en dessous si votre fréquence audio dépasse 2900 Hz). Chaque QSO suit la séquence standard, et chacun est enregistré dans le log.

| Point | Ce qu'il faut savoir |
| --- | --- |
| Puissance | Quand les deux signaux sont émis ensemble, chacun sort à demi-amplitude, soit environ 6 dB de moins. Avec un seul QSO, la puissance est entière. |
| Linéarité | Deux signaux simultanés demandent une émission propre : réglez le niveau audio pour que l'ALC ne travaille pas. |
| Nombre de stations | Une seule station supplémentaire à la fois. Les autres appelants attendent. |
| Abandon | Le second QSO est abandonné après 2 minutes sans réponse de la station. |
| Modes | FT8 seulement. |

Cette fonction est encore peu essayée sur l'air. Surveillez vos premiers QSO doubles dans le log.

## DXpéditions : Fox/Hound et SuperFox

JTDX-ON sait appeler une DXpédition qui trafique en mode Fox (vous êtes alors « Hound ») et décoder une DXpédition en SuperFox. Il ne sait pas émettre en Fox ni en SuperFox : ces rôles restent ceux de la DXpédition.

| Fonction | Où l'activer | Ce qu'elle fait |
| --- | --- | --- |
| Mode Hound | Bouton **Fox/Hound**, ou **Expédition DX › Activer le mode hound** | Adapte l'appel et la séquence aux règles du mode DXpédition de WSJT-X et au mode multi-réponses de MSHV. |
| Contrôle de fréquence | **Expédition DX › Utiliser le contrôle de la fréquence TX de hound** | Déplace votre fréquence d'émission comme le Fox le demande, sur les fréquences spéciales des DXpéditions. |
| Mode Super Hound | Bouton **SuperFox**, ou **Expédition DX › Activer le mode Super Hound (décodage SuperFox)** | Décode en plus le signal SuperFox. |

Les deux boutons sont verts quand la fonction est active et gris sinon.

### Mode Hound

Activez-le quand la DXpédition annonce un trafic « Fox/Hound », sur la fréquence qu'elle indique. Appelez-la ensuite comme une station ordinaire : JTDX-ON suit la séquence propre à ce mode. Coupez le mode Hound pour revenir au trafic normal.

### Mode Super Hound

Un signal SuperFox occupe environ 1,5 kHz et n'est émis que pendant les périodes paires (secondes 00 et 30). Le décodeur ordinaire ne le lit pas.

1. Passez en FT8 sur la fréquence annoncée par la DXpédition.
2. Activez **SuperFox**. La fréquence de réception se place sur 750 Hz, où commence normalement le signal du Fox.
3. Les messages du Fox s'affichent dans **Activité de la bande** comme des décodages FT8 normaux. **Seq. Auto** les traite donc comme d'habitude.

Le Fox est cherché à 50 Hz près autour de votre fréquence de réception. S'il n'est pas sur 750 Hz, placez la fréquence RX sur le bord bas de son signal.

Deux limites à connaître :

- **La signature du Fox n'est pas vérifiée.** WSJT-X contrôle en ligne que le SuperFox est bien la DXpédition annoncée. JTDX-ON ne le fait pas : un faux Fox ne serait pas signalé.
- **Pas encore validé sur une vraie DXpédition.** Le décodeur, repris de WSJT-X, décode un signal de test à −12 dB à chaque fabrication du programme. L'affichage et la suite du QSO attendent un essai réel.

## Satellite QO-100

Le bouton de bande **QO-100** place JTDX-ON sur le canal FT8 du satellite : 10489,540 MHz en descente et 2400,040 MHz en montée. Les QSO faits ainsi sont enregistrés comme des QSO satellite, dans la forme que LoTW attend.

### Réglage avec un transverter

Le poste ne travaille pas sur 10 GHz mais sur une fréquence intermédiaire (FI), par exemple 432,540 MHz ou 28,540 MHz. Indiquez-la à JTDX-ON :

1. Ouvrez **Réglages › Fréquences**, cadre **Calibrage de la fréquence**.
2. Dans la case **FI du poste pour QO-100**, tapez la fréquence que le poste doit prendre pour le canal QO-100, en MHz (par exemple `432.540`).
3. Cliquez **OK**, puis choisissez la bande **QO-100**.

JTDX-ON affiche alors 10489,540 MHz et envoie la FI au poste par le CAT.

### Ce qui est écrit dans le log

| Champ ADIF | Valeur |
| --- | --- |
| `FREQ`, `BAND` | La montée : 2400,040 MHz, 13cm |
| `FREQ_RX`, `BAND_RX` | La descente : 10489,540 MHz, 3cm |
| `PROP_MODE` | SAT |
| `SAT_NAME` | QO-100 |
| `SAT_MODE` | SX |

Les couleurs « nouveau DXCC » et « nouvelle bande » sont calculées sur la bande 13cm, celle où ces QSO sont enregistrés.

Deux précautions :

- **Sans cette case remplie et sans la bande QO-100 choisie**, un QSO fait sur 432,540 MHz est enregistré comme un QSO 70 cm ordinaire.
- **Une seule FI par profil.** Si vous utilisez deux transverters (FI en 70 cm et en 2 m, par exemple), créez un profil pour chacun dans le menu **Profil**.

## Carnet de trafic

Chaque QSO enregistré est écrit dans le fichier `wsjtx_log.adi` du dossier de données, puis transmis aux programmes et services que vous avez activés. Tout se règle dans **Réglages › Report**, sauf SWISSLOG Web et Club Log, qui ont leur fenêtre dans le menu **Dossier**.

### Enregistrer un QSO

Dans le cadre **Enregistrement**, choisissez entre deux façons de faire :

- **Fenêtre d'enregistrement du QSO** : une fenêtre de confirmation s'ouvre à la fin du QSO, et rien n'est enregistré tant que vous n'avez pas cliqué OK.
- **Activer l'enregistr auto du QSO** : le QSO est enregistré sans intervention.

Le bouton **Enreg. Qso** enregistre à tout moment le QSO en cours. Un même indicatif sur la même bande et dans le même mode n'est pas enregistré deux fois en 10 minutes par l'enregistrement automatique.

### Envoyer les QSO à un logger sur le PC

| Voie | Réglage dans l'onglet Report | Ce qui est envoyé |
| --- | --- | --- |
| Serveur UDP primaire | Cadre **Serveur UDP primaire** : adresse, port, et la case **Permettre l'envoi de données QSO ADIF enregistrées** | Les décodages, l'état du programme et chaque QSO enregistré, au format de WSJT-X |
| Second serveur UDP | **2ème serveur UDP**, **Port UDP**, case **Activer l'envoi vers un serveur UDP secondaire** | Le QSO en ADIF |
| Serveur TCP | **Serveur TCP**, **Port TCP**, case **Activer l'envoi vers le serveur TCP** | Le QSO en ADIF |

Le serveur UDP primaire est la voie utilisée par la plupart des loggers (Swisslog, Log4OM, Logger32) et par les programmes d'aide comme GridTracker. Le numéro de port doit être le même dans JTDX-ON et dans le logger ; la notice du logger indique lequel. Un logger sans liaison directe peut toujours importer le fichier `wsjtx_log.adi`.

Les valeurs d'origine sont le port 2237 pour le serveur UDP primaire, 2333 pour le second serveur UDP et 52001 pour le serveur TCP. Les trois voies n'envoient pas la même chose : un logger qui attend le format de WSJT-X ne reconnaît pas le texte ADIF du second serveur UDP. Ne cochez l'envoi vers le serveur TCP que si un programme écoute ce port ; sinon chaque QSO enregistré affiche un message d'erreur.

### SWISSLOG Web

JTDX-ON envoie chaque QSO enregistré à SWISSLOG Web par Internet.

1. Dans SWISSLOG Web, ouvrez **Fichier › Programmes externes (API)…** et cliquez **Créer la clé**. La clé n'est affichée qu'une fois : copiez-la.
2. Dans JTDX-ON, ouvrez **Dossier › SWISSLOG Web…**.
3. Cochez **Envoyer chaque QSO enregistré à SWISSLOG Web**, vérifiez l'**Adresse** et collez la **Clé**.
4. Cliquez **Tester la clé**. La réponse attendue est « OK - carnet …, SWISSLOG Web … ».
5. Cliquez **OK**.

La fenêtre affiche le nombre de **QSO en attente d'envoi** et le **Dernier envoi** : heure, résultat et temps de réponse du serveur. Sans Internet, le QSO est gardé dans un fichier d'attente et renvoyé tout seul chaque minute.

La clé est enregistrée en clair dans le fichier de réglages. SWISSLOG Web écarte les doublons : un QSO arrivé par deux chemins n'est ajouté qu'une fois.

### Club Log

La fenêtre **Dossier › Club Log et alertes…** ne sert pas à envoyer des QSO. Elle fait de votre log Club Log la référence pour savoir ce qui est nouveau : avec l'option activée, les couleurs « nouveau DXCC », « nouvelle bande » et « nouveau mode » sont calculées d'après Club Log et non d'après `wsjtx_log.adi`.

Il faut votre adresse e-mail Club Log, votre indicatif et un mot de passe d'application créé sur le site de Club Log. Sous Windows, ce mot de passe est gardé dans le Gestionnaire d'identification, pas dans le fichier de réglages. Le log est téléchargé au démarrage quand la copie locale est ancienne, ou par le bouton de rafraîchissement.

La même fenêtre règle les alertes pour les contrées qui vous manquent (nouveau DXCC, nouvelle bande, nouveau mode), par notification sur le bureau ou par Telegram.

### eQSL et PSK Reporter

Le cadre **Services de réseau** de l'onglet Report contient **Activer l'envoi vers eQSL**, avec votre nom d'utilisateur, votre mot de passe et le surnom de votre QTH, et **Permettre l'envoi sur PSK reporter**, qui publie les stations que vous décodez.

## Score Board de contest

Pendant un contest, JTDX-ON calcule votre score et l'envoie tout seul au Contest Online ScoreBoard ([contestonlinescore.com](https://contestonlinescore.com)), dans le format qu'utilisent les logiciels de contest. Aucun logiciel de contest n'est nécessaire à côté. La fenêtre est dans **Dossier › Score Board de contest…**.

### Réglage

1. Créez un compte sur le site du Score Board avec votre indicatif.
2. Cochez **Calculer le score du contest et l'envoyer au Score Board**.
3. Remplissez les trois cadres du tableau ci-dessous.
4. Cliquez **Envoyer maintenant** pour vérifier que le site accepte l'envoi. Le cadre **Score** affiche votre total et le résultat du dernier envoi.

| Cadre | À remplir |
| --- | --- |
| **Score Board en ligne** | L'adresse (celle proposée convient), votre indicatif, le mot de passe du site et l'intervalle d'envoi (2 minutes par défaut). |
| **Contest** | Les règles, l'identifiant du contest tel que le site le connaît (par exemple `WW-DIGI`), le début et la fin en UTC. |
| **Ma participation** | Indicatif, locator, puissance (HIGH, LOW ou QRP), assisté ou non, club. |

### Les règles de calcul

| Règles | Points | Multiplicateurs |
| --- | --- | --- |
| **WW Digi** | Selon la distance entre les deux locators | Champs de locator (JO, IN…), comptés sur chaque bande |
| **Autre contest** | Un nombre fixe de points par QSO, que vous fixez | Au choix : aucun, pays DXCC, champs de locator ou carrés de locator (JO20), sur chaque bande ou non |

Seuls les QSO enregistrés entre le début et la fin du contest sont comptés. Les doublons ne comptent pas. Le bouton **Effacer les QSO du contest…** remet le compteur à zéro avant un nouveau contest.

Trois limites :

- JTDX-ON envoie votre score mais n'affiche pas le classement : consultez-le sur le site.
- Le mot de passe du site est enregistré en clair dans le fichier de réglages.
- Le score calculé est indicatif. Le score officiel est celui que l'organisateur calcule à partir de votre log.

## Réception : sensibilité maximale

Le menu **Décodage › Sensibilité RX maximale** règle en un clic toutes les options du décodeur sur leur valeur la plus sensible. Ce sont aussi les réglages d'une installation neuve. Le décodeur est celui de JTDX : ce préréglage ne le rend pas plus sensible que JTDX réglé de la même façon à la main.

| Option du menu Décodage | Valeur choisie |
| --- | --- |
| Décodage FT8 › cycles de décodage | 3 |
| Décodage FT8 › Cycles de décodage SWL | 3 |
| Décodage FT8 › Sensibilité de la fréquence QSO RX | Haut |
| Décodage FT8 › sensibilité du décodeur | utiliser le sous-passement |
| Décodage FT8 › Recherche d'appels DX à large bande | activée |
| Décodage FT4 | Profond |
| Réglages FT8 (nombre de processus) | Auto |

Le préréglage active aussi le décodage assisté (« Hint ») et porte la liste des candidats à 100.

Le prix est un décodage plus long et un peu plus de faux décodages. Surveillez la valeur **Lag** affichée au-dessus des décodages : si elle reste au-dessus de 0,4, le PC ne suit pas, et il faut choisir moins de cycles de décodage.

La sensibilité dépend d'abord du son qui arrive au programme :

- laissez le curseur **RX** à 0 : le baisser n'améliore pas le rapport signal sur bruit ;
- sur le poste, coupez le réducteur de bruit et le notch automatique, et gardez un filtre large (environ 3 kHz) ;
- réglez l'AGC sur lent, ou coupez-le si le poste le permet.

## Hamlib : mise à jour par bouton

Hamlib est la bibliothèque qui pilote le poste par le CAT. Sous Windows, deux boutons de **Réglages › Trx** permettent de la remplacer sans réinstaller JTDX-ON, pour profiter d'un poste nouvellement pris en charge ou d'une correction.

| Bouton | Effet |
| --- | --- |
| **Mettre à jour Hamlib** | Télécharge la dernière bibliothèque Hamlib 4.7 publiée par le projet Hamlib et l'installe. La bibliothèque d'origine est gardée de côté. |
| **Annuler la mise à jour Hamlib** | Remet la bibliothèque livrée avec JTDX-ON. |

Dans les deux cas, fermez et relancez JTDX-ON pour que le changement prenne effet. Si un poste qui fonctionnait ne répond plus après une mise à jour, annulez-la.

JTDX-ON utilise la série 4.7 de Hamlib. La version 5 n'est pas compatible : remplacer le fichier à la main par une bibliothèque Hamlib 5 ne fonctionne pas. Sous Linux, Hamlib est intégré au paquet et se met à jour avec JTDX-ON ; ces deux boutons n'y figurent pas.

## Dépannage

La plupart des pannes viennent de la liaison avec le poste. Le message d'erreur de Hamlib dit à quelle étape elle échoue : cliquez **Afficher les détails** dans la fenêtre d'erreur pour le lire.

### Liaison avec le poste

| Ce que vous voyez | Cause probable | Que faire |
| --- | --- | --- |
| « Configuration non valable et l'ouverture de la connexion au Trx » | Windows refuse les réglages série : mauvais port, ou poignée de main matérielle non acceptée | Choisir le bon port COM (« Enhanced » pour un Yaesu en USB) et mettre **Poignée de main** sur **Aucune** |
| « Communication timed out », délai dépassé | Le port s'ouvre mais le poste ne répond pas : vitesse différente, mauvais port, poste éteint | Mettre la même vitesse que dans le menu CAT du poste, vérifier le port, redémarrer le poste |
| « Erreur d'E/S » en lisant ou en réglant la fréquence | La liaison s'est interrompue, ou le poste est resté en émission | Remettre le poste en réception, l'éteindre et le rallumer, puis relancer JTDX-ON |
| « Erreur de protocole » après une minute environ | Deux programmes parlent au poste en même temps (port partagé) | Ne laisser qu'un programme piloter le poste |
| **Test CAT** reste sans couleur | Le programme attend le poste | Attendre 20 secondes ; sinon cliquer **Annulé**, vérifier la poignée de main et recommencer |
| Le poste reste en émission après **Test PTT** | Le bouton est un interrupteur | Cliquer une seconde fois. S'il reste bloqué, éteindre le poste et préférer le PTT par **RTS** sur le port de l'interface |
| JTDX-ON se ferme sans message au démarrage | Le port CAT est déjà pris par un autre programme (défaut connu) | Fermer l'autre programme, ou démarrer avec un autre profil : `jtdx.exe -r essai` |

### Décodage et affichage

| Ce que vous voyez | Cause probable | Que faire |
| --- | --- | --- |
| Aucun décodage, indicateur de niveau à 0 dB | Aucun son n'arrive | Choisir la bonne **Entrée** dans **Réglages › Audio** |
| Aucun décodage, mais du son et des signaux visibles | Horloge du PC décalée | Synchroniser l'heure du PC par Internet |
| Toutes les stations affichées comme nouvelles | Le log n'est pas trouvé | Placer `wsjtx_log.adi` directement dans le dossier de données |
| Les réglages ont disparu au redémarrage | Fenêtre fermée sans **OK**, programme arrêté brutalement, ou autre profil ouvert | Valider par **OK**, fermer JTDX-ON normalement, vérifier le nom du profil dans le titre |

### Réseau

| Ce que vous voyez | Cause probable | Que faire |
| --- | --- | --- |
| DXCluster : « Connexion impossible » | Adresse ou port faux, ou cluster arrêté | Vérifier `NOM hôte:port` dans **Réglages › Report** |
| DXCluster : déconnexions répétées | Un autre programme est connecté avec le même indicatif | Mettre un identifiant avec un autre suffixe, par exemple `-7` |
| SWISSLOG Web : « La clé est refusée » | Clé mal copiée ou remplacée | Recréer une clé dans SWISSLOG Web et la coller |
| SWISSLOG Web : des QSO restent en attente | Pas d'Internet ou serveur injoignable | Ils partent tout seuls dès que le serveur répond |
| « Le QSO n'a pas pu être envoyé au serveur TCP » | La case **Activer l'envoi vers le serveur TCP** est cochée et aucun programme n'écoute ce port | Décocher la case dans **Réglages › Report**, ou lancer le logger qui écoute ce port. Le QSO est de toute façon dans le log de JTDX-ON |
| « Couldn't check for updates: HTTP 404 » | Version antérieure à la 1.0.0-rc7 | Installer à la main la dernière version |
| Linux : port série inaccessible | Utilisateur hors du groupe `dialout` | `sudo usermod -aG dialout $USER`, puis rouvrir la session |

### Signaler un plantage

Sous Windows, l'Observateur d'événements garde la trace d'un plantage. Ouvrez-le (touche Windows + R, puis `eventvwr`), allez dans **Journaux Windows › Application** et ouvrez la dernière ligne « Erreur » dont la source est « Application Error ». La ligne « Nom du module défaillant » indique où chercher : joignez-la à votre signalement, avec le numéro de version et le modèle du poste.

Depuis la version 1.20, JTDX-ON écrit aussi lui-même un rapport quand il s'arrête sur une erreur. Une fenêtre indique l'emplacement du fichier : `JTDX-ON-crash.txt`, dans le dossier de données (**Dossier › Ouvrir le répertoire des logs**). Joignez ce fichier à votre signalement. Le décodeur (`jtdxonjt9.exe`) est arrêté par Windows en même temps que le programme, même après un plantage : il ne reste plus actif dans le Gestionnaire des tâches.

## Menu Aide et liens

Le menu **Aide** donne accès à ce guide depuis le programme, sans connexion Internet, par la touche F1. Il s'affiche en français quand le programme est en français, en anglais dans les autres langues. En mode JTTY, les touches F1 à F8 lancent les macros : ouvrez alors le guide par le menu.

| Entrée du menu Aide | Touche | Ce qu'elle ouvre |
| --- | --- | --- |
| **Guide d'utilisation de JTDX-ON** | F1 | Ce guide, dans une fenêtre du programme, avec une case de recherche |
| **JTDX-ON sur GitHub (téléchargements et nouveautés)** |  | La page des versions, dans le navigateur |
| **Site web du JTDX**, **JTDX forum** |  | Le site et le forum du projet JTDX d'origine |
| **Téléchargez des échantillons …** |  | Des fichiers audio d'exemple à décoder |
| **Raccourcis clavier** | F3 | La liste des raccourcis |
| **Commandes spéciales de la souris** | F5 | Les clics particuliers sur la cascade et les décodages |
| **Liste restreinte de préfixes et suffixes** |  | Les préfixes et suffixes acceptés dans les indicatifs composés |
| **Rechercher les mises à jour…** |  | La vérification immédiate d'une nouvelle version |
| **À propos de JTDX-ON** | Ctrl+F1 | Le numéro de version et les auteurs |

### Liens

| Quoi | Adresse |
| --- | --- |
| Téléchargements | [github.com/on6dp/jtdx-on/releases](https://github.com/on6dp/jtdx-on/releases) |
| Code source et présentation | [github.com/on6dp/jtdx-on](https://github.com/on6dp/jtdx-on) |
| Ce guide en ligne | [docs/GUIDE.fr.md](https://github.com/on6dp/jtdx-on/blob/jtdx-on/docs/GUIDE.fr.md) |
| Le guide en anglais | [docs/GUIDE.en.md](https://github.com/on6dp/jtdx-on/blob/jtdx-on/docs/GUIDE.en.md) |
| Description détaillée des apports de JTDX-VU (en anglais) | [docs/README-JTDX-VU.md](https://github.com/on6dp/jtdx-on/blob/jtdx-on/docs/README-JTDX-VU.md) |

### Signaler un problème

Signalez un problème à ON6DP en indiquant le numéro de version (dans le titre de la fenêtre), le modèle du poste, ce que vous faisiez et le message d'erreur exact. Une capture d'écran de la fenêtre concernée fait gagner du temps.

### Licence

JTDX-ON est un logiciel libre, sous licence GNU GPL version 3, comme JTDX, JTDX-VU et WSJT-X dont il dérive. Les auteurs de chaque partie sont cités dans **Aide › À propos de JTDX-ON**.
