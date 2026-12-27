# Feuille de route

English version: [TODO.md](TODO.md). Ce qui est déjà fait est dans le [CHANGELOG](../CHANGELOG.md).

Ce sont des idées, pas des promesses : certaines ne seront peut-être jamais faites, et rien ici n'est figé. Les règles :
- **Ordre de priorité** : d'abord les problèmes fonctionnels (ce qui donne un mauvais résultat, fait perdre des données ou ne marche pas comme annoncé), ensuite les demandes faites sur les forums et par les utilisateurs (les plus anciennes et les plus fréquentes d'abord), puis tout le reste.
- Un thème par version mineure, une version à la fois. Chacune est essayée par les utilisateurs (bêta, release candidate) avant que la suivante commence. Pendant le développement d'une version, une préversion numérotée (`3.3.0-beta.1`, `beta.2`...) est publiée de temps en temps quand quelques changements valent d'être essayés, pas une par changement. Les corrections seules vont dans une version de correction (`3.x.y`) quand quelque chose d'urgent ne peut pas attendre la version mineure suivante.
- La feuille de route bouge avec les retours. Une idée prévue pour une version peut changer de version, ou être réunie avec une autre, quand une demande ou une autre idée les rapproche (par exemple, filtrer par date et fixer une date utilisent le même code, elles sont donc dans la même version).
- Les sources des demandes : le forum « Comments » du programme d'origine, forum.antp.be (120 sujets lus le 22/10/2026), puis les issues et discussions de ce projet.
- Rien n'est écrit pour une idée dont personne n'a besoin : une idée attend une vraie demande ou un vrai problème.

## Prochaine correction (3.6.1)

Noté le 26/12/2026 en vérifiant les textes Flathub de la 3.6.0, à corriger dans la version suivante (le tag v3.6.0 ne change pas) :

- **Runtime Flatpak** : la compilation Flathub de la 3.6.0 signale que org.kde.Platform 6.12 est disponible. Y passer dans le manifeste (projet et dépôt Flathub), après une compilation et un essai.
- **MetaInfo, description** : citer les livres numériques EPUB à côté des tags MP3 et images (lus depuis la 3.2).
- **MetaInfo, icône de la zone de notification** : le manifeste Flatpak ne donne pas la permission D-Bus nécessaire, elle y est donc grisée (constaté sur la version de test Flathub de la 3.6.0, le 26/12/2026). Soit ajouter la permission (à discuter d'abord), soit écrire dans les nouveautés qu'elle n'est pas disponible en Flatpak.

## Où nous en sommes (26/12/2026)

- **3.6.0** publiée le 26/12/2026 : version finale, même code de programme que la 3.6.0-rc.2.
- **3.6.0-rc.2** publiée le 26/12/2026, le même jour que la 3.6.0-rc.1, avec une correction (fichier associé du RAW emporté par un JPEG).
- **3.6.0-rc.1** publiée le 26/12/2026 depuis `dev/3.6.0` (bêtas des 17, 19 et 23/12/2026) : balises GPS, noms trop longs pour la destination, icône dans la zone de notification, zip portable qui garde les réglages, traductions complétées, interface de droite à gauche.
- **3.5.0** publiée le 14/12/2026 (préréglages, nouvelles balises de masque, réparation d'encodage, énumération par lettres, noms aléatoires). Avant elle : la **3.4.0** (02/12/2026), la **3.3.0** et la **3.3.1** (24 et 25/11/2026), la **3.2.0** (20/11/2026).
- **Diffusion** : Flathub, le Microsoft Store, winget (tous les trois en 3.5.0), AppImageHub et Portable Linux Apps.
- **CI et signature** : les jobs Linux x86-64, Linux ARM64, AppImage (Ubuntu 22.04) et Windows tournent à chaque pull request, à chaque push sur `main`, `dev/**` et `fix/**`, et à chaque tag. Le dépôt sandbox est privé et n'a pas d'Actions : la CI tourne dans le dépôt de production. Les fichiers Linux portent une signature GPG détachée faite sur l'ordinateur du développeur ; une signature faite par la CI a été étudiée le 03/12/2026 et n'a pas été faite (voir « Idées à évaluer »). Les fichiers Windows ne sont pas signés.

## Versions à venir, dans l'ordre

### 3.3 : corrections et les dates des fichiers (publiée en 3.3.0 et 3.3.1)

Pas de 3.2.1 à part : les corrections attendent la 3.3, pour qu'une seule version les porte toutes au lieu d'une série de petites. Les problèmes fonctionnels passent d'abord, puis la plus ancienne demande des forums.

**Fait** (voir le CHANGELOG) : les corrections laissées par la 3.2.1 prévue (un lancement `-q` et une fenêtre ouverte ne s'écrasent plus l'historique l'un de l'autre ; l'annulation supprime les fichiers copiés avec « Copier au lieu de renommer » s'ils sont inchangés, et les garde avec un message sinon), la première vraie mise à jour du dépôt Flathub, les vérifications de l'AppImage et de son metainfo, et les captures d'écran des nouvelles boîtes (Filtrer les fichiers, Mettre les dates d'après l'EXIF).

**Les dates des fichiers**

- **Remettre la date de modification d'un fichier en accord avec sa date de prise de vue EXIF** (publié dans la 3.3.0, clic droit « Mettre les dates d'après l'EXIF... », `--set-dates-from-exif` ; demandé de nombreuses fois, « sur la liste des choses à faire » de l'original depuis 2005). Cas typique : des photos copiées dont la date du système de fichiers a été écrasée. Seule la date de modification est concernée : elle se change de la même façon sous Windows et sous Linux. La date de création est exclue : elle ne se change pas sous Linux avec les outils standard (à vérifier), et une simple copie la remet à zéro. Les dates lues dans un nom de fichier viendraient plus tard, seulement sur demande.
  **Choix délibéré, avec des garde-fous** (les originaux des photos ne doivent pas pouvoir être falsifiés par accident ni facilement) :
  - La date vient du fichier lui-même (EXIF). Aucune date saisie à la main, et aucune date inventée : un fichier sans date EXIF est laissé tel quel et le journal le dit.
  - Le programme ne change que la date du système de fichiers, jamais le contenu du fichier : la date de prise de vue EXIF et les tags ne sont pas touchés.
  - Une opération à part, jamais activée par défaut, avec une confirmation qui dit ce qui va être fait. L'aperçu montre l'ancienne et la nouvelle date de chaque fichier.
  - Le journal garde l'ancienne et la nouvelle date, et l'historique permet d'annuler.
  - En ligne de commande, la fonction demande son option explicite.
  - La documentation (guide, aide, README) dit que la date de modification n'est pas une preuve d'authenticité et que, pour des originaux à valeur de preuve, il faut travailler sur des copies (option « Copier au lieu de renommer »).
- **Filtrer par date et/ou heure** (publié dans la 3.3.0, clic droit « Filtrer les fichiers... » ; les mêmes filtres en ligne de commande sont publiés dans la 3.4.0) : garder les fichiers dont la date de modification, de création ou de prise de vue EXIF tombe dans une période ou à une heure de la journée (« tout ce qui a été pris entre 14 h et 15 h »), et aussi par taille.

### 3.4 : choisir les fichiers (publiée en 3.4.0)

Publiée le 02/12/2026 (bêtas du 28/11 et du 30/11/2026), essayée sous Windows 11 et sous Fedora (Flatpak) :
- **Filtrer par masque ou expression régulière** : un critère « Le nom correspond » dans Filtrer les fichiers, et une ligne « Seulement les fichiers nommés » dans Ajouter des dossiers et la fenêtre du glisser-déposer (avant l'ajout).
- **Retrouver un fichier** dans la liste (Ctrl+F) : par nom, dossier, date ou heure, avec Suivant, Précédent et Tout sélectionner.
- Ligne de commande : les mêmes filtres (`--filter-*`), et le choix de ce que le fichier journal garde (`--log-keep`) ; une valeur non comprise donne le code de sortie 4.
- Ligne de commande : `--dry-run` vérifie une ligne sans rien renommer (idée et première version de fbrcrsi).
Laissé pour plus tard : la ligne « Seulement les fichiers nommés » ne concerne que les fichiers (les dossiers ne sont pas filtrés par nom), et un masque ou une expression n'est pas enregistré avec les autres options.

### 3.5 : réutiliser et réparer les noms

Publié dans la 3.5.0 le 14/12/2026. Laissé pour plus tard : le changement de casse.

- **Préréglages pour toutes les actions** (fait) : nommer et enregistrer les réglages de n'importe quelle action (« Photos : date + compteur »), comme la grille de l'action 3 peut déjà l'être.
- **Nouvelles balises** (fait) : `%size%` et d'autres attributs de fichier ; sommes de contrôle (`%crc32%`, `%md5%`, `%sha1%`).
- **Réparer les noms mal encodés** (fait, option du remplacement de chaînes multiples) (UTF-8 lu comme ISO-8859-1 après un aller-retour Linux/Windows), en option au lieu d'une grille de remplacement.
- **Énumération par lettres** (fait ; `A`...`Z`, `AA`, `AB`...).
- **Noms aléatoires, plus d'options** (fait, et les noms sont uniques dans tout un lot) : aujourd'hui un masque et trois méthodes de tirage seulement. Ajouter les jeux de caractères précis où tirer (chiffres, minuscules/majuscules, liste personnalisée, exclusion des caractères qui se ressemblent comme `0/O`, `1/l`) et des règles de préfixe/suffixe. Remarque fondée reçue d'un lecteur.

### 3.6 : métadonnées des photos, davantage

**Périmètre figé le 2026-12-08** (`dev/3.6.0`, 3.6.0-dev.10) : plus de nouvelle fonction. Ce qui suit et n'est pas marqué fait va à une version suivante, sauf décision contraire. Bêtas en décembre 2026, code figé avec la 3.6.0-rc.1 (26/12/2026).

- **Noms trop longs pour la destination (#88), en deux lots.** Reçu d'un lecteur le 06/12/2026 (titres CJK, 3 octets par caractère, un nom de plus de 255 octets échoue à destination sous Linux) ; l'aide n'a qu'une note pour l'instant (#87). Estimation : 2 jours avec tests et documentation.
  - *Lot 1, avertissement et message clair* (fait sur `dev/3.6.0`, le 08/12/2026) (environ une demi-journée, 3.6.0-beta.1) : une seule vérification après le calcul du nouveau nom, dans `core`, que l'aperçu et le renommage partagent. La limite vient du dossier de destination (`pathconf(_PC_NAME_MAX)` sous Linux, mis en cache par dossier ; 255 unités UTF-16 sous Windows). L'aperçu signale la ligne (couleur, infobulle avec la longueur en octets et la limite) ; `File::rename` dit « nom trop long (N octets, limite M) » au lieu du texte système (vérifier le texte que Qt donne pour `ENAMETOOLONG`). Tests : noms de 254 et 257 octets, limite par dossier. Non couvert : la limite du chemin entier sous Windows (`MAX_PATH`).
  - *Lot 2, raccourcissement au choix de l'utilisateur* (fait sur `dev/3.6.0` en 3.6.0-dev.4, sous forme d'option ; essayé à la main sous Windows le 08/12/2026, Linux à essayer) (environ une journée, après le lot 1) : extension gardée, coupe à une limite de caractère UTF-8, désactivé par défaut (option et/ou bouton « raccourcir les noms signalés » dans l'aperçu, aussi en ligne de commande). Des noms raccourcis peuvent devenir identiques : `numberDuplicates` ajoute alors `_01`, ce qui rallonge le nom, donc raccourcir et numéroter à nouveau jusqu'à stabilité, dans les deux passes (aperçu et renommage) sinon l'aperçu mentirait. Touche le dialogue Options, `AppOptions`, les fichiers `.lng` (EN, FR), l'aide (pages tags EPUB et MP3, options, aperçu).
- **Le zip portable ne doit pas écraser les réglages de l'utilisateur (#91)** : FAIT en 3.6.0-dev.5, à essayer à la main : le zip contient un marqueur vide `antrenamer-qt.portable` au lieu d'un `.ini` (`appsettings.cpp`, `package-win.ps1`). Au premier lancement sans réglages, le programme propose d'importer les réglages/historique et/ou les préréglages d'une version installée (dev.8 : demandé une seule fois, ensuite un bouton dans les Options). Sauvegarde `.ini.bak` au premier lancement d'une nouvelle version : faite le 23/12/2026. Signalé par @RobyOne77 le 2026-12-07.
- **Icône dans la zone de notification (testeur PortableApps.com, 08/12/2026), faite sur `dev/3.6.0` en 3.6.0-dev.2, pas encore essayée à la main** : une icône avec trois options, toutes désactivées par défaut : démarrer réduit, réduire dans la zone de notification, et le bouton de fermeture (X) qui cache la fenêtre dans la zone de notification. Demande `QSystemTrayIcon`, un menu (afficher, quitter), une garde pour ne pas interrompre un renommage en cours, les options dans le dialogue et dans `AppOptions`, les fichiers `.lng` (EN, FR) et l'aide. Le paquet portable ne peut pas l'ajouter : c'est du code du programme.
- **IPTC** : lire plus de champs, et l'IPTC des fichiers TIFF (le bloc IPTC est lu dans les JPEG aujourd'hui).
- **EXIF** : balises GPS faites sur `dev/3.6.0` (3.6.0-dev.9 : latitude, longitude, altitude) ; reste : plus de 39 balises, la MakerNote (objectif, numéro de série).
- **Formats récents** : HEIC/HEIF, AVIF, JPEG XL ; RAW des boîtiers récents (à vérifier pour chaque nouveau boîtier : date, sous-secondes, orientation).
- **XMP** : les attributs `exif:` d'un sidecar (date, GPS) et les réglages `crs:` (Camera Raw), pas encore associés.
- **Sidecars des nouveaux logiciels photo** : voir le suivi de maintenance.

### 3.7 : audio

Tags FLAC, OGG, M4A (première limite du guide utilisateur ; commentaires Vorbis d'abord, M4A en dernier), durée et débit des fichiers MP3, dossiers nommés d'après les tags qu'ils contiennent (« artiste - album »).

- **« Copier au lieu de renommer » par action** du lot (aujourd'hui une option globale).
  (déplacé depuis la 3.5 le 05/12/2026 : cela touche le moteur de renommage et le journal d'annulation, pas seulement l'interface) Repoussé de la 3.6 à la 3.7 le 2026-12-08 (la 3.6 contient déjà assez de changements).

- **Plus de langues et écriture de droite à gauche (testeur PortableApps.com, 08/12/2026)** : le testeur renvoie à des traducteurs de la sous-section Localizations de PortableApps.com, qui peuvent fournir d'autres fichiers `.lng` (même format qu'Ant Renamer), dont des langues de droite à gauche. Les fichiers peuvent être ajoutés sans code. La droite à gauche (arabe, hébreu) demande du code : direction `Qt::RightToLeft` choisie selon la langue, et une vérification de chaque dialogue et du tableau d'aperçu. Relire chaque fichier avant de l'ajouter (encodage, en-tête `LocalName`, aucune clé manquante) et citer les traducteurs dans `Authors`. Repoussé à la 3.7 le 2026-12-08 : le travail commence sur sa propre branche `dev/rtl` (les essais de droite à gauche d'abord). Fusionné dans dev/3.6.0 le 16/12/2026 (livré avec la 3.6.0, pas la 3.7).

### 3.8 : vidéo et documents

Vidéo (MP4, MKV) : date de prise de vue, durée, pour nommer les vidéos comme les photos. Propriétés des fichiers PDF et des documents Office (titre, auteur, année).

## Suivi de maintenance

Pas une version : un ensemble de vérifications, faites à date fixe et sur événement, qui gardent le programme en état de marche. Chaque vérification se termine par une ligne dans le CHANGELOG (ou « rien à faire ») et, si besoin, une mise à jour de `docs/TESTED_PLATFORMS_fr.md`.

| Quoi | Quand | Ce qui est vérifié |
|---|---|---|
| **Nouvelle version de Qt** (mineure 6.x, nouvelle LTS) | à chaque sortie de Qt, et avant de relever ou d'abandonner le Qt minimal | Compilation et tests sous Windows (MSYS2), Ubuntu, Raspberry Pi ; avertissements d'obsolescence ; haute définition, thème sombre et style de Windows 11 ; le Qt minimal de l'AppImage (construite sur Ubuntu 22.04, Qt 6.5) et le runtime Flathub. |
| **Chaîne d'outils et CI** | chaque trimestre | MSYS2 : la CI et les scripts utilisent UCRT64 (MINGW64 est obsolète), à l'essai dans la branche `test/ucrt64` ; images des runners GitHub (une ancienne image Ubuntu finit par disparaître) ; version de clang-tidy ; avertissements d'un nouveau GCC/Clang. Le job ARM64 tourne sur `ubuntu-24.04-arm`, gratuit pour les dépôts publics seulement. |
| **Distributions Linux** | chaque nouvelle Ubuntu LTS ou Debian stable | Installation et démarrage du `.deb`, démarrage de l'AppImage (glibc), Flatpak ; paquets dont dépend le `.deb`. |
| **Sidecars** | à chaque version majeure d'un logiciel photo, et sur signalement | Voir plus bas. Règle : un sidecar suit sa photo quand elle est renommée, et un sidecar que le programme ne connaît pas est laissé tranquille, jamais abîmé. |
| **EXIF et métadonnées** | tous les six mois, et pour chaque nouveau boîtier signalé | Balises nouvelles ou modifiées (Exif 3.0, chaînes UTF-8), nouveaux formats RAW et MakerNotes, champs de sous-secondes, fuseaux horaires (`OffsetTime`). Un fichier d'essai par format dans les tests. |
| **Logiciels photo** | sur signalement | Ce qu'un photographe utilise à côté du programme : Lightroom, Capture One, DxO, darktable, RawTherapee, ON1, digiKam, les logiciels des fabricants d'appareils. Pour chacun : ses sidecars (`.xmp`, `.dop`, `.cos`, `.pp3`...), le catalogue qui se casse quand un fichier est renommé (et quoi dire à l'utilisateur). |
| **Traductions** | à chaque nouveau texte | Fichiers `.lng` alignés sur `English.lng`, `ANTREN_MISSING=1` sur chaque boîte de dialogue, pages d'aide en EN et FR seulement (les pages croates et tamoules ont été retirées en 3.4). |
| **Paquet PortableApps.com** | à chaque version, et sur retour des testeurs | Construit hors du dépôt (le dossier `90-distribution`) : le fichier ini du lanceur PortableApps n'est pas dans le code. Garder ses sections de langue (`[Language]`, `[LanguageStrings]`, `[LanguageFile]`, `[FileWrite1]`, qui écrivent la langue de la plateforme dans le fichier de réglages) et reconstruire avec le Launcher Generator et l'Installer de PortableApps.com. Fil sur le forum PortableApps.com (Beta Testing, puis un sujet de publication une fois accepté), et fil Localizations ouvert le 08/12/2026 : relire tout fichier `.lng` posté là (encodage, en-tête, balises). Environ 170 textes du port Qt (section `<QtPort>`) ne sont traduits qu'en français et en chinois simplifié ; les 25 autres langues les montrent en anglais. |
| **Documents** | à chaque release | CHANGELOG, WHATS_NEW, USER_GUIDE et les versions anglaises, BUILDING / ARCHITECTURE / CONTRIBUTING quand la structure change, captures d'écran quand l'interface change, la ligne de version du MetaInfo. |
| **Paquets et diffusion** | à chaque release | Installeur Windows et version portable, `.deb` amd64 et arm64, AppImage avec son `.zsync`, Flathub (pull request sur `flathub/fr.morfredus.AntRenamerQt`, `master` est protégée). La pull request winget, les fiches des catalogues (AppImageHub, Softpedia et d'autres : voir le journal de visibilité). À évaluer : Scoop, Chocolatey, un paquet AUR (seulement si quelqu'un le demande et le maintient). Les fichiers Linux (`.deb` amd64 et arm64, AppImage) viennent du run CI du commit étiqueté ; seules les sommes de contrôle et la signature GPG sont faites sur l'ordinateur du développeur. La demande au Microsoft Store (3.3.1, envoyée le 29/11/2026) : noter si un installeur non signé est accepté ; si oui, chaque version demande une nouvelle demande. |
| **Licence** | quand une dépendance ou une contribution arrive | Le portage est sous GPL v2 ou ultérieure. Passer à la GPL v3 est permis, mais seulement avec une vraie raison (une dépendance ou une contribution sous une licence incompatible avec la v2). Cela touche `LICENSE`, la boîte À propos, `README`, `CONTRIBUTING`, `docs/PRESENTATION`, le copyright du `.deb`, le MetaInfo Flatpak et le fichier de licence de l'installeur. |
| **Sécurité** | à chaque signalement, et à chaque mise à jour de Qt | `SECURITY_fr.md` ; l'export CSV (injection de formule, corrigée en 3.1.0-rc.3), les chemins et noms de fichiers venant de l'extérieur. |

## Idées à évaluer

Pas de version pour l'instant ; chacune attend un vrai besoin.

- **Aperçu des images** dans la liste des fichiers (aujourd'hui seulement l'option d'ouvrir le fichier au double-clic). Lourd pour les gros RAW ; des miniatures lues dans le JPEG intégré suffiraient.
- **La deuxième instance transmet sa ligne de commande à la fenêtre ouverte** (chemins, tâche, `-g -x`), la met au premier plan et quitte, au lieu de la boîte d'information. Demande qu'une fenêtre occupée par un traitement refuse ou mette la commande en file, et un verrou lié au dossier des réglages. La voie simple (boîte et sortie) est en place et suffit jusqu'ici.
- **Un fichier de commandes** (`.cmd`/`.sh`) écrit pour un renommage ultérieur (annuler après la fermeture du programme est fait : l'historique est conservé).
- **Signature de code des fichiers Windows** (voulue par certains sites de téléchargement comme Softonic, et elle évite l'avertissement SmartScreen). La fondation de signature a refusé les candidatures le 13/11/2026 et le 16/12/2026 : pas encore assez de visibilité publique (étoiles, forks, contributeurs, articles et discussions externes). À redemander quand le projet sera mieux connu. Les voies payantes (un abonnement, environ 500 USD par an ; un certificat comme celui de Certum pour l'open source, à partir d'environ 50 EUR par an) ne valent pas le coût pour un logiciel libre pour l'instant. Le programme et l'installeur portent déjà des informations de version, dont toute signature a besoin.
- **Date de création des fichiers** : seulement si un utilisateur la demande, et seulement là où le système le permet (Windows).
- **Menu contextuel moderne de Windows 11**, sur demande.
- **Qualité du code, facultatif** (peu utile) : `std::span` pour `exportPreview`, `qScopeGuard` pour `LocalFree` dans `lastSysError()`, règle de nommage (`readability-identifier-naming`) maintenant que clang-tidy est en place.
- **Signature GPG des paquets Linux par la CI** (étudiée le 03/12/2026, non faite : la signature reste locale). Elle demanderait une sous-clé de signature `[S]` sur la clé du projet (aujourd'hui la clé principale signe et n'a qu'une sous-clé de chiffrement), exportée seule, gardée comme secret dans un environnement GitHub protégé (tags et lancements manuels seulement, avec une approbation), une clé publique republiée (`docs/antrenamer-qt-public.asc`), et la signature locale gardée pour les options `--local-*`. Une signature voudrait alors dire « faite par le workflow » au lieu de « faite sur l'ordinateur du développeur ».
- **Attestations de provenance des builds** (Sigstore, `actions/attest-build-provenance`) : aucune clé à garder, vérifiées avec `gh attestation verify`. Seulement un complément à la signature GPG, qui est la vérification promise dans le README.

## Écartées

- **Une version macOS**, pour le moment (étudié le 27/12/2026) : sur la branche `port/macos`, la CI compile le programme et passe ses tests sur macOS sans aucune modification du code, mais personne n'a encore utilisé la fenêtre sur un Mac ; les volontaires peuvent [le compiler et l'essayer](https://github.com/morfredus/ant-renamer-qt/blob/port/macos/docs/BUILD_MACOS.md) (en anglais). Ce qui bloque un téléchargement est le certificat Apple (99 USD par an) : sans lui, macOS bloque l'application téléchargée, et la dépense est disproportionnée pour un logiciel libre. Il n'y a pas non plus de Mac pour tester ou reproduire les bugs. À reconsidérer si cela change.
- **Une version Windows 32 bits** (testeur PortableApps.com, sous condition : « si utile ») : vérifié le 08/12/2026, le dépôt `mingw32` de MSYS2 n'a pas de Qt 6 (313 paquets, aucun Qt ; Qt 6 ne prend d'ailleurs plus en charge Windows 7 ni 8 en 32 bits). Compiler Qt 6 soi-même ou changer de chaîne serait disproportionné. Le paquet PortableApps reste en `Requires64bitOS=yes`.
- **Une balise dans le masque pour placer le numéro des noms en double** (actions Date et heure et EXIF), au lieu de `_01` avant l'extension : choix délibéré, pas utile. Le suffixe en fin de nom est ce que fait un logiciel courant ; la balise serait vide sans collision et laisserait son séparateur dans le nom ; l'action Énumération et sa balise `%num%` placent déjà un compteur n'importe où. Seulement si quelqu'un le demande vraiment (commencer alors par le format du suffixe : `_01`, `-1`, ` (1)`).
- **Numérotation automatique des noms en double dans toutes les actions** (`_1`, `_2`...) : faite pour Date et heure et EXIF, où les rafales de photos en ont besoin. Dans les autres actions, un nom déjà pris est une erreur de réglage que l'utilisateur doit voir : il est refusé et journalisé ; l'action Énumération et sa balise `%num%` placent déjà un compteur où l'utilisateur le veut. À reconsidérer si un vrai cas se présente.
- **Lire les données `.dop`** : format propre à DxO.
- **Détection de doublons**, retouche d'images, surveillance d'un dossier, conversion de formats, écriture des tags MP3 depuis les noms de fichiers : hors de ce à quoi sert le programme, comme l'a répondu l'auteur de l'original.
- **Une ligne de commande plus riche** : l'actuelle suffit pour l'automatisation.
- **Renommer depuis le presse-papiers** : trop spécifique.
- **Règles `install()` de CMake** : faites, un seul `cmake --install` sert les paquets Linux.
- **Pointeurs `File*` dans `FileList`** : les adresses sont stables (le vecteur contient des `unique_ptr`) ; le seul risque est un pointeur gardé après `remove()`.
- **Signature de `moveFile(..., QString& err)`** : trois appelants, tous testent le résultat.
- **Une empreinte pour vérifier un fichier avant une annulation après redémarrage** : la taille et la date de modification suffisent ; une empreinte n'ajouterait que le cas très rare d'un remplacement de même taille et même date, pour plus de code et plus de lecture des fichiers.
