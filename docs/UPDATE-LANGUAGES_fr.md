# Mettre à jour à la main les traductions d'un Ant Renamer Qt installé

English version: [UPDATE-LANGUAGES.md](UPDATE-LANGUAGES.md).

Ant Renamer Qt ne fait que lire les fichiers de langue de son dossier `Languages`. Les fichiers de la 3.6.0 fonctionnent avec toutes les versions 3.x antérieures, et servent surtout à la 3.5.x : en les copiant, la plupart des textes encore affichés en anglais passent dans votre langue. La mise à jour vers la 3.6.0 fait la même chose sans aucune de ces étapes.

Une partie de ces textes a été traduite à l'aide d'un traducteur en ligne. Essai fait avec la 3.0.0, la 3.4.0 et la 3.5.0 : chaque nouveau fichier se charge et le programme démarre, les entrées qu'une ancienne version ne connaît pas sont ignorées. Si c'est votre langue maternelle et que vous repérez une incohérence ou une formulation mal traduite, merci de [la signaler](https://github.com/morfredus/ant-renamer-qt/issues).

## Où est le dossier

| Votre installation | Dossier | Possible ? |
|---|---|---|
| Installateur Windows, pour vous seul | `%LOCALAPPDATA%\Programs\Ant Renamer Qt\Languages` | oui |
| Installateur Windows, pour tous | `C:\Program Files\Ant Renamer Qt\Languages` | oui, droits administrateur |
| Zip portable Windows | `Languages`, à côté du programme | oui |
| Paquet Linux `.deb` | `/usr/share/antrenamer-qt/Languages` | oui, avec `sudo` |
| Microsoft Store, Flatpak, AppImage | lecture seule | non : attendez la mise à jour en 3.6.0 |

## Les étapes

1. Sur la [page des versions](https://github.com/morfredus/ant-renamer-qt/releases), prenez la 3.6.0-beta.2 ou une plus récente et téléchargez **Source code (zip)**. Ouvrez l'archive : les fichiers sont dans `app/Languages`.
2. Fermez Ant Renamer Qt.
3. Copiez votre dossier `Languages` ailleurs, **en dehors** du dossier du programme. C'est votre sauvegarde.
4. Copiez le fichier `.lng` de votre langue dans le dossier `Languages` en remplaçant l'ancien. Ne remplacez pas `English.lng` : c'est la référence de votre version.
5. Lancez le programme. *Options > Langue* affiche la mention du traducteur en ligne.

Pour revenir en arrière, recopiez votre sauvegarde par-dessus le dossier. Une mise à jour ou une réinstallation du programme remplacera ces fichiers, c'est normal.

La liste des formats de date (action Date et heure) reste en anglais avant la 3.6.0 : il fallait modifier le programme.

En 3.5.x, l'hébreu affiche les textes traduits mais la fenêtre reste de gauche à droite.
