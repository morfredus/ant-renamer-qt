# Ant Renamer Qt : nouveautés et assistance

**Ant Renamer Qt** est un portage C++/Qt 6 d'Ant Renamer 2.13 d'Antoine Potten, réalisé par Frédéric Biron. Il est développé en parallèle du programme d'origine : il a son propre exécutable (`antrenamer-qt`), son dossier d'installation et ses réglages, donc les deux peuvent être installés côte à côte. Les fichiers de job (`.arb`) sont les mêmes : chaque programme lit les jobs de l'autre. Le reste de cette aide décrit Ant Renamer Qt ; elle est partie de l'aide d'Ant Renamer 2.13 et a été mise à jour. Ce qui est nouveau, par rapport au programme d'origine, est listé ci-dessous.

## Nouveautés

- **Windows récents et Linux** : Windows 10 et 11 (chemins longs, écrans haute résolution, thème sombre) et Linux (paquets `.deb` amd64 et arm64, AppImage).
- **Tags ID3v2** : l'opération ["Infos des tags mp3"](actions_fr.md) lit les tags ID3v2.2, 2.3 et 2.4 en plus de l'ID3v1. Les valeurs ID3v2 sont utilisées en priorité.
- **Compteur dans l'opération EXIF** : l'opération ["Infos EXIF"](actions_fr.md) a un tag `%num%` avec les mêmes réglages que l'énumération (départ, chiffres, incrément, retour au départ dans chaque dossier), voir [formatage de chaînes](format_fr.md).
- **Menu contextuel de l'Explorateur Windows** : *Options* \> *Fichiers & Dossiers* ajoute "Ajouter à Ant Renamer Qt" au menu du clic droit sur les fichiers et dossiers. Tout ce que vous sélectionnez est envoyé dans la fenêtre déjà ouverte. Sous Windows 11, l'entrée est dans "Afficher plus d'options" (ou Maj+F10).
- **Mode portable** : les réglages sont enregistrés dans le fichier `antrenamer-qt.ini`. Quand ce fichier est à côté du programme, tout reste dans ce dossier (clé USB, aucune trace sur l'ordinateur). Sinon il est dans votre profil utilisateur. La case des *Options* \> *Affichage* déplace les réglages de l'un à l'autre. Les anciens réglages `Renamer.xml` ne sont pas importés.
- **Plus d'options** : jeu d'icônes (Scrows, Windows XP, Windows XP Large, et le nouveau jeu vectoriel « Modern »), police forcée, largeur automatique des colonnes, appliqués immédiatement ; les barres d'outils sont déplaçables ; la liste des langues indique version, auteurs et commentaires.
- **Aide intégrée** : cette fenêtre, avec la table des matières de l'aide d'origine.
- **Ligne de commande** : voir [paramètres en ligne de commande](params_fr.md) (`-q` pour un lancement silencieux sans aucune fenêtre, `--dry-run` pour vérifier une ligne sans rien renommer, `--shell`, `--install-shell`, `--remove-shell`, et les [filtres](params_fr.md#filters) `--filter-*` et `--log-keep`).
- **Disposition moderne de l'interface** : une autre présentation de la fenêtre principale, avec les trois pages sur un seul écran (en bandes ou en colonnes), et des opérations du job que l'on peut modifier. C'est celle d'une nouvelle installation depuis la 3.1 (écran unique, en bandes) ; si vous aviez déjà des réglages, vous gardez la disposition que vous aviez. La disposition classique reste disponible dans les options. Voir [disposition moderne de l'interface](modernui_fr.md).
- **Tri naturel** : la liste des fichiers trie « fichier 2 » avant « fichier 10 » par défaut ; l'ordre alphabétique du programme d'origine est une option (*Options* \> *Fichiers & Dossiers*).
- **IPTC et XMP dans l'opération EXIF** : mots-clés, titre, légende, auteur, lieu, note... utilisables dans le masque (`%IptcKeywords%`, `%XmpTitle%`...), voir [Tags EXIF, IPTC et XMP](metadata_tags_fr.md). Le fichier XMP associé à une image est lu aussi.
- **Les fichiers associés suivent leur image** : renommer une image renomme aussi ses fichiers `.xmp`, `.dop`, `.pp3`... (IMG.xmp, IMG.CR2.xmp, IMG.dop...), et un JPEG emporte son fichier RAW (IMG.ORF, IMG.CR2...), et l'annulation les remet ([Options](options_fr.md) \> *Traitement*, activé par défaut).
- **Jokers** dans le [remplacement de chaîne](actions_fr.md#stringrepl) (`*` et `?`), et une option pour donner **le même numéro aux fichiers de même nom** et d'extensions différentes (JPG + RAW) dans les opérations Énumération et EXIF.
- **Opération EPUB** : l'opération [« Infos EPUB »](actions_fr.md#epub) nomme les livres numériques d'après leurs métadonnées (auteur, titre, année, éditeur, langue, ISBN, série et numéro).
- **Historique des renommages** : chaque opération du job est une passe qui peut être annulée, toujours à partir de la dernière de sa session, et le bouton *Historique* (Maj+F12) permet de revenir à une passe précise. L'historique est conservé à la fermeture du programme, session par session (une session est un lancement du programme). Le bouton Annuler peut l'ouvrir à la place (*Options* \> *Fichiers & Dossiers*). Voir [la fenêtre principale](main_fr.md).
- **Filtrer les fichiers** : le bouton entonnoir de la [liste des fichiers](files_fr.md#filter) (F4, et le menu du clic droit) garde, ou retire, les fichiers qui correspondent à un nom (masques ou expression régulière), une période, une heure de la journée (« tout ce qui a été pris entre 14 h et 15 h ») et une taille, sur la date de modification, la date de création ou la date de prise de vue EXIF. Rien n'est touché sur le disque.
- **Seulement certains fichiers à l'ajout** : la ligne « Seulement les fichiers nommés » de [Ajouter des dossiers et de la fenêtre du glisser-déposer](addfiles_fr.md#addfolders) n'ajoute que les fichiers dont le nom correspond (masques ou expression régulière).
- **Rechercher dans la liste** : Ctrl+F ouvre une fenêtre qui retrouve un fichier de la [liste des fichiers](files_fr.md#find) par son nom, son dossier, sa date ou son heure et le sélectionne.
- **Mettre les dates d'après l'EXIF** : « Mettre les dates d'après l'EXIF... » dans le menu du clic droit de la [liste des fichiers](files_fr.md#setdates) donne aux fichiers leur date de prise de vue EXIF comme date de modification (photos copiées dont la date a été écrasée). Un tableau montre d'abord l'ancienne et la nouvelle date, rien ne change avant votre confirmation, le contenu des fichiers n'est jamais touché, les fichiers associés suivent leur photo, et l'historique peut annuler. En ligne de commande : [`--set-dates-from-exif`](params_fr.md).
- **Bouton "Seulement modifiés"** dans la [liste des fichiers](files_fr.md) : masque les fichiers dont le nom ne change pas dans l'aperçu.
- **Export de l'aperçu** : « Exporter l'aperçu... » dans le menu clic droit de la [liste des fichiers](files_fr.md) écrit les noms actuels et nouveaux dans un fichier CSV, ou les seuls nouveaux noms dans un fichier texte.
- **Journal en CSV** : le [journal](log_fr.md) est enregistré par défaut en fichier CSV qu'Excel et LibreOffice ouvrent avec les accents corrects.
- **Remplacement de chaîne, où** : *Seulement au début* (par défaut), *Seulement à la fin* ou *N'importe où dans le nom* dans l'opération [Remplacement de chaîne](actions_fr.md#stringrepl).
- **Thème clair et sombre** : un bouton de la barre d'outils bascule aussitôt ; *Options* \> *Affichage* peut aussi suivre le système.
- **Recherche de nouvelle version** : facultative (désactivée par défaut), une fois par jour, voir les [Options](options_fr.md#display).

## Assistance

L'assistance pour Ant Renamer Qt se fait sur GitHub : [github.com/morfredus/ant-renamer-qt](https://github.com/morfredus/ant-renamer-qt/)

- **Issues** : pour signaler un bug ou demander une fonction. Indiquez la version du programme (fenêtre *À propos*), votre système (Windows ou Linux, version) et les étapes pour reproduire le problème.
- **Discussions** : pour les questions, l'aide et les idées.

Merci de ne pas signaler les problèmes d'Ant Renamer Qt à l'auteur du programme d'origine : Ant Renamer 2.x est supporté par son auteur sur [www.antp.be/software/renamer/fr](https://www.antp.be/software/renamer/fr).
