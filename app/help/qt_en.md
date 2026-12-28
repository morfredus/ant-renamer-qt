# Ant Renamer Qt: news and support

**Ant Renamer Qt** is a C++/Qt 6 port of Ant Renamer 2.13 by Antoine Potten, made by Frédéric Biron. It is developed in parallel with the original program: it has its own executable (`antrenamer-qt`), installation folder and settings, so both can be installed side by side. The batch files (`.arb`) are the same, so each program reads the batches of the other. The rest of this help describes Ant Renamer Qt; it started from the help of Ant Renamer 2.13 and has been brought up to date. What is new, compared with the original program, is listed below.

## What is new

- **Recent Windows and Linux**: Windows 10 and 11 (long paths, high resolution screens, dark theme) and Linux (`.deb` packages for amd64 and arm64, AppImage).
- **ID3v2 tags**: the ["Use mp3 tag info"](actions_en.md) action reads ID3v2.2, 2.3 and 2.4 tags, in addition to ID3v1. ID3v2 values are used first.
- **Counter in the EXIF action**: the ["Use EXIF info"](actions_en.md) action has a `%num%` tag with the same settings as the enumeration (start, digits, increment, restart in each folder), see [formatting strings](format_en.md).
- **Windows Explorer context menu**: *Options* \> *Files & Folders* adds "Add to Ant Renamer Qt" to the right-click menu of files and folders. Everything you select is sent to the window that is already open. On Windows 11 the entry is under "Show more options" (or Shift+F10).
- **Portable mode**: the settings are stored in the file `antrenamer-qt.ini`. When this file sits next to the program, everything stays in that folder (USB key, no trace on the computer). Otherwise it is in your user profile. The checkbox in *Options* \> *Display* moves the settings from one place to the other. Old `Renamer.xml` settings are not imported. Unzipping a new portable version over the old one keeps your settings and history, and at the first start of a new version the settings file is copied to `antrenamer-qt.ini.bak`.
- **More options**: icon set (Scrows, Windows XP, Windows XP Large, and the new vector set "Modern"), forced font, automatic column width, applied immediately; toolbars can be moved; the list of languages shows version, authors and comments.
- **Built-in help**: this window, with the table of contents of the original help.
- **Command line**: see [command-line parameters](params_en.md) (`-q` for a silent run without any window, `--dry-run` to check a line without renaming anything, `--shell`, `--install-shell`, `--remove-shell`, and the [filters](params_en.md#filters) `--filter-*` and `--log-keep`).
- **Modern interface layout**: another presentation of the main window, with the three pages on one screen (in bands or in columns), and actions of the batch that can be edited. It is the default of a new installation since 3.1 (single screen, in bands); if you already had settings, you keep the layout you had. The classic layout stays available in the options. See [modern interface layout](modernui_en.md).
- **Natural sort**: the Files list sorts "file 2" before "file 10" by default; the alphabetical order of the original program is an option (*Options* \> *Files & Folders*).
- **IPTC and XMP in the EXIF action**: keywords, title, caption, author, place, rating... can be used in the mask (`%IptcKeywords%`, `%XmpTitle%`...), see [EXIF, IPTC and XMP tags](metadata_tags_en.md). The XMP sidecar file of a picture is read too.
- **Sidecar files follow their picture**: renaming a picture also renames its `.xmp`, `.dop`, `.pp3`... files (IMG.xmp, IMG.CR2.xmp, IMG.dop...), and a JPEG takes its RAW file along (IMG.ORF, IMG.CR2...), and the revert puts them back ([Options](options_en.md) \> *Processing*, enabled by default).
- **Wildcards** in [String replacement](actions_en.md#stringrepl) (`*` and `?`), and an option to give **the same number to files with the same name** and different extensions (JPG + RAW) in the Enumeration and EXIF actions.
- **EPUB action**: the ["Use EPUB info"](actions_en.md#epub) action names e-books from their metadata (author, title, year, publisher, language, ISBN, series and number).
- **History of the renamings**: every action of the batch is a pass that can be undone, always from the last one of its session, and the *History* button (Shift+F12) lets you go back to a given pass. The history is kept when the program is closed, session by session (a session is one run of the program). The Undo button can open it instead (*Options* \> *Files & Folders*). See [the main window](main_en.md).
- **Filter files**: the funnel button of the [Files list](files_en.md#filter) (F4, and the right-click menu) keeps, or removes, the files that match a name (masks or a regular expression), a period, a time of the day ("everything shot between 14:00 and 15:00") and a size, on the modification date, the creation date or the EXIF shooting date. Nothing is touched on the disk.
- **Only some files when adding**: the "Only files named" line of [Add folders and of the drag and drop window](addfiles_en.md#addfolders) adds only the files whose name fits (masks or a regular expression).
- **Find in the list**: Ctrl+F opens a window that finds a file of the [Files list](files_en.md#find) by name, folder, date or time and selects it.
- **Set dates from EXIF**: "Set dates from EXIF..." in the right-click menu of the [Files list](files_en.md#setdates) gives the files their EXIF shooting date as modification date (photos that were copied and whose date was overwritten). A table shows the old and the new date first, nothing changes before you confirm, the content of the files is never touched, the sidecar files follow their picture, and the history can undo it. On the command line: [`--set-dates-from-exif`](params_en.md).
- **"Changed only" button** in the [Files list](files_en.md): hides the files whose name does not change in the preview.
- **Export of the preview**: "Export preview..." in the right-click menu of the [Files list](files_en.md) writes the current and new names to a CSV file, or the new names only to a text file.
- **Log as a CSV**: the [log](log_en.md) is saved by default as a CSV file that Excel and LibreOffice open with the accents right.
- **String replacement, where**: *Only at the beginning* (default), *Only at the end* or *Anywhere in the name* in the [String replacement](actions_en.md#stringrepl) action.
- **Light and dark theme**: a button of the toolbar switches at once; *Options* \> *Display* can also follow the system.
- **Check for a new version**: optional (off by default), once a day, see [Options](options_en.md#display). When a newer version exists, the "Download for my system" button starts the download of the right file.
- **Presets for every action**: give a name to the settings of an [action](actions_en.md) and pick them again later; about thirty ready-made ones come with the program.
- **File size and checksums in the masks**: `%size%`, `%crc32%`, `%md5%` and `%sha1%`, see [formatting strings](format_en.md).
- **More ways to number and repair names**: [enumeration](actions_en.md#enum) by letters (A, B... Z, AA), [random names](actions_en.md#random) drawn from the characters you choose, and repair of badly encoded names in the [multiple strings replacement](actions_en.md#multstrrepl).
- **GPS position of the photos**: `%GPSLatitude%`, `%GPSLongitude%` and `%GPSAltitude%` in the EXIF action, see [EXIF, IPTC and XMP tags](metadata_tags_en.md).
- **Names too long for the destination**: shown in red in the [preview](files_en.md) and refused with a clear message, or shortened if you ask for it (*Options* \> *[Processing](options_en.md#processing)*).
- **Notification area icon**: start minimized, minimize or close to the notification area (*Options* \> *[Display](options_en.md#display)*, off by default).
- **Languages**: the texts added by the port are translated in nearly every language, with the help of an online translator (reports of mistakes are welcome), and the interface is mirrored for languages written from right to left. Arabic is translated, the Hebrew translation is started.

## Support

Support for Ant Renamer Qt is provided on GitHub: [github.com/morfredus/ant-renamer-qt](https://github.com/morfredus/ant-renamer-qt/)

- **Issues**: to report a bug or ask for a feature. Please give the version of the program (*About* window), your system (Windows or Linux, version) and the steps to reproduce the problem.
- **Discussions**: for questions, help and ideas.

Please do not report problems of Ant Renamer Qt to the author of the original program: Ant Renamer 2.x is supported by its author at [www.antp.be/software/renamer](https://www.antp.be/software/renamer/).
