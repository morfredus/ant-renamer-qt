# Compiler Ant Renamer Qt

Comment le projet est compilé, testé et empaqueté. Pour la structure du code voir [ARCHITECTURE_fr.md](ARCHITECTURE_fr.md) ; pour contribuer voir [CONTRIBUTING_fr.md](../CONTRIBUTING_fr.md). ([English version](BUILDING.md))

## Prérequis

- Un compilateur C++20 (g++ est celui qu'utilise le projet ; MSVC est prévu dans les fichiers CMake).
- CMake 3.21 ou plus récent, et Ninja.
- Qt 6.4 ou plus récent (6.4.2 est le Qt d'Ubuntu 24.04 et de Linux Mint 22, le plus ancien avec lequel le projet est compilé ; n'utilisez pas une API ajoutée après la 6.4) : modules Core, Widgets et Network (plus les outils Qt, `windeployqt`, sous Windows).

Rien d'autre : aucune bibliothèque tierce.

| Plateforme | Installation |
|---|---|
| Windows | [MSYS2](https://www.msys2.org/), puis dans un shell MSYS2 UCRT64 : `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-tools` |
| Debian / Ubuntu | `sudo apt install cmake ninja-build g++ qt6-base-dev libgl1-mesa-dev` |

## Organisation de la compilation

- Le **moteur** (`core/`) est une bibliothèque statique, `rencore`, qui ne dépend que de QtCore.
- L'**application** (`app/`) est l'exécutable `antrenamer-qt` (Qt Widgets et Network). Il utilise `rencore`.
- Les avertissements du compilateur (`-Wall -Wextra -Wshadow`) sont activés pour GCC et Clang ; le code compile sans aucun. La CI compile avec `-DANTREN_WERROR=ON` (un avertissement fait échouer la compilation) et lance clang-tidy (`.clang-tidy`). Pour le lancer vous-même : configurez avec `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`, puis `clang-tidy -p <dossier de compilation> core/*.cpp app/*.cpp` (sous Windows : `pacman -S mingw-w64-ucrt-x86_64-clang-tools-extra` dans MSYS2).
- Trois programmes de test : `test_core` (moteur seul), `test_panel` (l'éditeur d'actions, sans fenêtre) et `test_filter_dialog` (la boîte Filtrer les fichiers).
- La version vient du fichier `VERSION` à la racine, source unique : CMake la lit et la passe au programme.
- `CMakePresets.json` contient les réglages par plateforme : une compilation, c'est toujours `cmake --preset <nom>` puis `cmake --build --preset <nom>`.

CMake ne compile rien lui-même : il génère des fichiers Ninja dans un dossier de build, et Ninja lance le compilateur.

## Presets

| Preset | Pour | Dossier de build |
|---|---|---|
| `linux` | Linux x86-64, natif | `build/` |
| `linux-arm64` | Linux ARM64, natif (par exemple un Raspberry Pi) | `build-arm64/` |
| `linux-arm64-cross` | ARM64 compilé depuis un x86-64 | `build-arm64-cross/` |
| `mingw` | Windows, MinGW-w64 (MSYS2) | `build-mingw/` |

Les dossiers de build sont ignorés par git et peuvent être supprimés à tout moment.

## Compiler et tester

```bash
# Linux x86-64
cmake --preset linux && cmake --build --preset linux
ctest --test-dir build --output-on-failure
```

```bash
# Windows, dans un shell MSYS2 UCRT64
cmake --preset mingw && cmake --build --preset mingw
ctest --test-dir build-mingw --output-on-failure
```

Sous Windows, `scripts\windows\vscode-mingw.ps1 build` (ou `configure`, `run`, `clean`) retrouve MSYS2 tout seul et lance les mêmes commandes ; c'est ce qu'utilisent les tâches VS Code. Le preset `mingw` prend la variable d'environnement `QT_ROOT` comme emplacement de Qt quand elle est définie ; dans un shell MSYS2, Qt est trouvé de toute façon.

Les tests n'ont pas besoin d'écran : `test_panel` et `test_filter_dialog` règlent eux-mêmes `QT_QPA_PLATFORM=offscreen` (pas sous Windows, où le greffon `windows` déployé est le seul et rien n'est affiché).

Ne partagez pas un dossier de build entre deux systèmes (par exemple configuré depuis WSL puis utilisé sous Windows) : le cache CMake garde le chemin des sources. `vscode-mingw.ps1` supprime un dossier de build dont le cache pointe vers un autre chemin.

### Compilation croisée ARM64

`cmake --preset linux-arm64-cross` demande un sysroot ARM64 contenant Qt 6, indiqué par la variable d'environnement `ARM64_SYSROOT` (voir `cmake/toolchains/linux-aarch64.cmake`). Facultatives : `ARM64_CROSS_PREFIX` (par défaut `aarch64-linux-gnu-`) et `ARM64_QT_HOST_PATH` (un Qt 6 hôte de même version, pour que moc et rcc s'exécutent nativement). Compiler directement sur une machine ARM64 avec le preset `linux-arm64` est bien plus simple. La CI le fait sur un runner ARM64 (job `linux-arm64`, artefact `linux-arm64-deb`), et le script de release y prend le `.deb` arm64 ; la compilation croisée ne sert plus qu'avec `--local-arm64`.

## Ce que fait une compilation

1. **Configuration** : CMake lit `CMakeLists.txt` et `app/CMakeLists.txt`, lit `VERSION`, trouve Qt et écrit les fichiers Ninja. Rien n'est encore compilé.
2. **Code généré** : `moc` (le compilateur de méta-objets de Qt, `CMAKE_AUTOMOC`) génère un `moc_*.cpp` pour chaque en-tête qui déclare une classe Qt ; `rcc` (`CMAKE_AUTORCC`) transforme `app/resources.qrc` (icônes, bitmaps, `default.xml`) en fichier C++, ce qui les embarque dans l'exécutable. Sous Windows, `app/app.rc` (icône et manifeste) est compilé avec `windres`.
3. **Compilation** de chaque `.cpp` en fichier objet.
4. **Archivage** des objets de `core/` dans `librencore.a`.
5. **Édition de liens** : `test_core` = sa source + `rencore` ; `antrenamer-qt` = les objets de `app/` + `rencore` + Qt ; `test_panel` = sa source + quelques fichiers de `app/` + `rencore`.
6. **Après la compilation** : `app/Languages/` et `app/help/` sont copiés à côté de l'exécutable à chaque compilation (cible `antrenamer-data` ; le dossier d'aide est vidé d'abord, une page supprimée ne reste donc pas ; `cmake --build <dossier> --target antrenamer-data` les rafraîchit seuls, même programme lancé). Sous Windows, `windeployqt` copie ensuite les DLL et les plugins Qt, et `scripts/windows/deploy-mingw.sh` les DLL MinGW, de sorte que `build-mingw/app/antrenamer-qt.exe` démarre par double-clic.

```
core/*.cpp ── compilation ──> librencore.a ─┬─> test_core
                                            ├─> test_panel
app/*.cpp + code moc/rcc ── compilation ────┴─> antrenamer-qt(.exe)
app/Languages + app/help ── copie ──────────> à côté de l'exécutable
```

## Où le programme cherche ses fichiers

- **Langues et aide** : `Languages/` et `help/` à côté de l'exécutable (Windows, dossier de build), sinon `<préfixe>/share/antrenamer-qt/` (paquets Linux).
- **Images et `default.xml`** : à l'intérieur de l'exécutable (ressources Qt).
- **Réglages** : `antrenamer-qt.ini` à côté de l'exécutable si ce fichier existe (mode portable) ; le zip contient à la place un marqueur vide `antrenamer-qt.portable`, qui active aussi le mode portable, pour que le décompresser par-dessus une copie existante n'écrase jamais les réglages, sinon dans le dossier de données utilisateur de Qt : `%APPDATA%\AntRenamerQt\Ant Renamer Qt\` sous Windows, `~/.local/share/AntRenamerQt/Ant Renamer Qt/` sous Linux.

## Paquets

Tous les paquets sont écrits dans `dist/`.

| Plateforme | Commande | Résultat |
|---|---|---|
| Windows | `powershell -ExecutionPolicy Bypass -File scripts\windows\package-win.ps1` | `AntRenamerQt-<version>-win64-portable.zip` et, si Inno Setup 6 est installé, `AntRenamerQt-<version>-win64-setup.exe` |
| Debian / Ubuntu | `scripts/linux/package-deb.sh` | `AntRenamerQt-<version>-linux-<arch>.deb` |
| Linux, toute distribution | `scripts/linux/package-appimage.sh` | `AntRenamerQt-<version>-x86_64.AppImage` |
| Linux, Flatpak (Flathub) | `flatpak-builder --user --install --force-clean build-dir packaging/flatpak/fr.morfredus.AntRenamerQt.yaml` | l'application installée pour l'utilisateur |

- `package-win.ps1` compile, prépare les fichiers utiles à l'exécution, puis lance Inno Setup avec `installer/antrenamer-qt.iss` pour l'installeur (ses tâches comprennent les deux choix de la recherche de nouvelle version, écrits sous les noms `checkUpdates` et `checkPrereleases` dans le fichier de réglages de l'utilisateur : ces clés doivent garder les noms de `app/appsettings.cpp`). Le zip contient un `antrenamer-qt.ini` vide, qui active le mode portable.
- `package-deb.sh` attend une compilation terminée (`--build <dossier>` pour la choisir). Le paquet dépend du Qt du système (les dépendances sont détectées depuis le binaire, ou depuis le sysroot en compilation croisée) et installe le programme dans `/usr/bin`, les langues et l'aide dans `/usr/share/antrenamer-qt`.
- `package-appimage.sh` télécharge `linuxdeploy` et son greffon Qt dans `.cache/` la première fois (une connexion Internet est nécessaire une fois). Les deux sont épinglés à une version et vérifiés par un SHA-256 dans le script (`LD_TAG`/`LD_SHA256`, `QT_TAG`/`QT_SHA256`) : un fichier dont l'empreinte diffère est refusé. Pour les mettre à jour, changer les tags, télécharger les fichiers et recalculer les empreintes avec `sha256sum`.
- `packaging/flatpak/` contient le manifeste Flatpak (`….local.yaml` est le même compilé depuis la copie de travail, pour l'essayer avant qu'un tag existe ; il demande `flatpak-builder` et le runtime et le SDK KDE de Flathub), le fichier AppStream (`.metainfo.xml` : description, captures, versions) et l'icône est `app/antrenamer-qt.svg`. Flathub compile depuis le tag Git indiqué dans le manifeste (`tag` et `commit`) : avant de soumettre une version, renseigner les deux ainsi que la date de la version dans le `.metainfo.xml`, avec une `<description>` pour la version (un `<p>` et un `<ul>` de `<li>`, en anglais, quelques lignes) : sans elle, la page Flathub affiche « No changelog provided ». Sous Flatpak le programme n'a pas d'accès réseau, la recherche de nouvelle version y est donc masquée (`runsInFlatpak()` dans `app/updatecheck.h`).
- L'AppImage doit être construit sur un système ancien : il embarque Qt mais utilise la bibliothèque C (glibc) de la machine qui l'exécute, et un programme construit sur un système plus récent refuse de démarrer sur un plus ancien. Le catalogue AppImage teste sur Ubuntu 22.04 (glibc 2.35) ; le job `appimage` de `build.yml` le construit donc là (Qt 6.5 via `install-qt-action`, car le Qt 6.2 d'Ubuntu 22.04 est plus ancien que le 6.4 requis). Ne publiez pas un AppImage construit sur Ubuntu 24.04 (glibc 2.39).
- L'AppImage embarque les informations de mise à jour (`gh-releases-zsync`) et le script écrit aussi `AntRenamerQt-<version>-x86_64.AppImage.zsync` (nécessite `zsyncmake`, paquet apt `zsync`) : publiez les deux fichiers dans la release, sinon AppImageUpdate ne pourra pas le mettre à jour.
- Le job Linux de `build.yml` lance aussi `appstreamcli validate --no-net` sur le fichier AppStream généré (paquet apt `appstream` ; à la main : `appstreamcli validate build/app/fr.morfredus.AntRenamerQt.metainfo.xml`).
- `.github/workflows/build.yml` compile sous Linux et Windows à chaque pull request, à chaque push sur une branche `dev/**` ou `fix/**`, à chaque tag de version (`v*`), à chaque push sur `main` (ainsi le run du commit que tague une release porte toujours les artefacts Windows que le script de release télécharge) et à la demande (`workflow_dispatch`). Il lance les tests, et garde les paquets Windows comme artefacts du workflow.

## Options de ligne de commande du programme

| Option | Effet |
|---|---|
| `-b fichier.arb` (ou un `.arb` seul) | Charge un job |
| `-g` | Lance le renommage |
| `-x` | Quitte à la fin |
| `-a[fFr]` | Ce que les chemins suivants ajoutent : `f` fichiers, `F` dossiers, `r` récursif ; jokers acceptés |
| `--shell chemin...` | Utilisé par le menu de l'Explorateur : ajoute les chemins à la fenêtre déjà ouverte |
| `--install-shell` / `--remove-shell` | Ajoute ou retire l'entrée du menu contextuel de l'Explorateur, puis quitte |

Aides de développement (variables d'environnement) : `ANTREN_PROFILE_DIR=dossier` remplace le dossier du profil utilisateur pour les réglages et l'historique (les tests de la ligne de commande l'utilisent : Qt ignore `APPDATA` sous Windows), `ANTREN_MISSING=1` journalise les textes sans traduction dans toutes les boîtes de dialogue ; `ANTREN_SHOT=fichier.png` enregistre une capture de la fenêtre puis quitte (avec `ANTREN_TAB`, `ANTREN_DELAY`, `ANTREN_DIALOG`, `ANTREN_DTAB` et `ANTREN_HELPTOPIC` pour choisir la page ou la boîte, `ANTREN_SIZE=LxH` pour fixer la taille de la fenêtre, `ANTREN_THEME_TOGGLE=n` pour appuyer n fois sur le bouton clair / sombre, `ANTREN_ACTION=n` pour choisir l'opération `n` (0 à 13) sur la page Opérations et `ANTREN_PREVIEW=1` pour actualiser l'aperçu d'abord). Avec un fichier `antrenamer-qt.ini` à côté du programme (mode portable) contenant `language=French`, c'est ainsi que sont faites les captures d'écran de l'aide sans toucher à vos propres réglages. `scripts/make-screenshots.sh` (sous Linux après une compilation avec le preset `linux`, sans écran, ou dans Git Bash après une compilation MinGW) refait toutes les captures de `docs/screenshots` de cette façon, avec des fichiers d'exemple créés dans `C:\Photos\Brittany` (Linux : `~/antrenamer-demo`) ; `--only modern` laisse la disposition classique de côté, `--only about` ne refait que les quatre captures « À propos », les seules qui montrent la version, et `--only dialogs` les quatre des deux boîtes ci-dessous. `ANTREN_DIALOG` accepte `help`, `options` (avec `ANTREN_DTAB`), `about`, `filter` (la boîte Filtrer les fichiers, avec un critère de nom), `find` (la fenêtre de recherche, avec un texte tapé et « Tout sélectionner » enfoncé), `adddialog` (la fenêtre Ajouter des dossiers, avec un masque tapé) et `setdates` (la boîte Mettre les dates d'après l'EXIF, à ouvrir avec le paramètre `--set-dates-from-exif`). `scripts/make-help-screenshots.sh` (mêmes conditions, plus Python avec Pillow et numpy) refait les images de l'aide intégrée (`app/help/img`, `*_en.png` et `*_fr.png` : les pages, les options, les deux boîtes et les bandeaux de barres d'outils) dans `C:\arshots\Paris` (`--modern` : sans la disposition classique) ; les deux scripts lancent le programme sur une copie avec ses propres réglages et son propre historique, et `make-sample-dates.py` fabrique les photos de la boîte des dates.
