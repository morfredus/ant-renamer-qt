# À propos de l'auteur, crédits & liens

---

Le programme d'origine, Ant Renamer, a été créé par Antoine Potten à l'aide de Borland Delphi 7. Son code est libre.

Ant Renamer Qt, un portage C++/Qt 6 basé sur ce code libre (version 3.x, pour Windows 10 et 11 et pour Linux), est développé en parallèle de l'original par Frédéric Biron.

Ce portage est né d'un problème d'affichage : sous Windows 11, avec l'option « Bêta : utiliser le format Unicode UTF-8 pour la prise en charge des langues à l'échelle mondiale » activée, des losanges apparaissaient dans l'interface du programme d'origine.

---

Ce programme est un logiciel libre ; vous pouvez le redistribuer et/ou le modifier selon les termes de la Licence Publique Générale GNU telle que publiée par la Free Software Foundation ; soit la version 2 de la licence, soit (à votre convenance) toute version ultérieure.

Ce programme est distribué dans l'espoir qu'il sera utile, mais SANS AUCUNE GARANTIE, sans même la garantie implicite de COMMERCIALISATION ou d'ADÉQUATION À UN USAGE PARTICULIER. Consultez la [Licence Publique Générale GNU](https://www.gnu.org/licenses/gpl-2.0.html) pour plus de détails.

---

## Contact

- Assistance pour Ant Renamer Qt (issues et discussions) : [github.com/morfredus/ant-renamer-qt](https://github.com/morfredus/ant-renamer-qt/)
- Assistance par e-mail (sans compte GitHub) : [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr)
- Page de l'Ant Renamer d'origine : [www.antp.be/software/renamer/fr](https://www.antp.be/software/renamer/fr)

## Composants et outils

Icônes des barres d'outils : le jeu « Scrows » (collection de glyphes de Virtual Plastic) et les jeux « Windows XP » viennent du programme d'origine ; le jeu « Moderne » est dessiné par Ant Renamer Qt lui-même.

Utilisés par Ant Renamer Qt, pour le construire et le publier :

- [Qt 6](https://www.qt.io/) (interface, expressions régulières, XML)
- [GCC](https://gcc.gnu.org/) et [MSYS2](https://www.msys2.org/) (environnement UCRT64 : compilateur et Qt pour les fichiers Windows)
- [CMake](https://cmake.org/) et [Ninja](https://ninja-build.org/) (compilation)
- [Inno Setup](https://www.jrsoftware.org/) (procédure d'installation sous Windows)
- [linuxdeploy](https://github.com/linuxdeploy/linuxdeploy) (AppImage)
- [Flatpak](https://flatpak.org/) et le runtime [KDE](https://kde.org/) Platform (paquet Flatpak)
- [clang-tidy](https://clang.llvm.org/extra/clang-tidy/) (analyse statique)
- [GitHub Actions](https://github.com/features/actions) (compilations, tests et paquets à chaque modification)
- [GnuPG](https://gnupg.org/) (signature des paquets Linux)

## Merci à

- Antoine Potten, auteur du programme d'origine
- 大眼仔~旭, pour la traduction d'origine en chinois simplifié
- wcxu21, pour la mise à jour de la traduction en chinois simplifié

## Traductions

- Allemand : Volker Schmidt
- Arabe : Ds1s1 ([ds1s1s1](https://github.com/ds1s1s1))
- Biélorusse : dzmitry\[li\]
- Bulgare : N.Nedelev
- Catalan : Hiro5
- Chinois (simplifié) : 林繁 (Lin Fan), 大眼仔\~旭, 无名用户
- Chinois (traditionnel) : Jim Liu
- Coréen : Seunghoe Yang
- Croate : Damir13
- Espagnol : Vico//Koby, Roberto Paiva & elega, Carlos A Medina R
- Finnois : Kari Eveli
- Français : Antoine Potten
- Grec : Wasilis Mandratzis
- Hébreu : John Sunday ([johntranslate10](https://github.com/johntranslate10))
- Hongrois : Zoltán Danhauser
- Italien : Salvatore Meschini
- Japonais : 日本語 (Asabukuro)
- Néerlandais : Ivo Blaauw
- Polonais : Arek Czak
- Portugais (Brésil) : Ulisses F Braga
- Russe : Denny
- Slovaque : Sepp Winkler
- Suédois : Karin Andersson
- Tamoul : தமிழ்நேரக்குழு
- Tchèque : GVG
- Ukrainien : Nazar Tychkivskyi
