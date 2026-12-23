# Update the translations of an installed Ant Renamer Qt by hand

Version française : [UPDATE-LANGUAGES_fr.md](UPDATE-LANGUAGES_fr.md).

Ant Renamer Qt only reads the language files of its `Languages` folder. The files of 3.6.0 work with every earlier 3.x version, mostly useful for 3.5.x: copying them turns most of the texts still shown in English into your language. Upgrading to 3.6.0 does the same without any of these steps.

Part of these texts was translated with an online translator. Tested with 3.0.0, 3.4.0 and 3.5.0: every new file loads and the program starts, the entries an older version does not know are ignored. If you are a native speaker and find a mistake or an awkward wording, please [report it](https://github.com/morfredus/ant-renamer-qt/issues).

## Where the folder is

| Your installation | Folder | Possible? |
|---|---|---|
| Windows installer, for you only | `%LOCALAPPDATA%\Programs\Ant Renamer Qt\Languages` | yes |
| Windows installer, for all users | `C:\Program Files\Ant Renamer Qt\Languages` | yes, administrator rights |
| Windows portable zip | `Languages`, next to the program | yes |
| Linux `.deb` | `/usr/share/antrenamer-qt/Languages` | yes, with `sudo` |
| Microsoft Store, Flatpak, AppImage | read only | no: wait for the update to 3.6.0 |

## Steps

1. On the [releases page](https://github.com/morfredus/ant-renamer-qt/releases), take 3.6.0-beta.3 or later and download **Source code (zip)**. Open it: the files are in `app/Languages`.
2. Close Ant Renamer Qt.
3. Copy your `Languages` folder somewhere else, **outside** the program folder. This is your backup.
4. Copy the `.lng` file of your language into the `Languages` folder and replace the old one. Do not replace `English.lng`: it is the reference of your version.
5. Start the program. *Options > Language* shows the note about the online translator.

To go back, copy your backup over the folder. A later update or reinstallation of the program replaces these files, which is expected.

The list of date formats (Date & time action) stays in English before 3.6.0: that needed a change in the program.

Hebrew in 3.5.x shows the translated texts but the window stays left to right.
