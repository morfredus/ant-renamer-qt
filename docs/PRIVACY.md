# Privacy policy

([Version française](PRIVACY_fr.md))

Last update: 2026-11-28. Applies to Ant Renamer Qt, whatever the way it is obtained (installer, portable zip, Microsoft Store, `.deb`, AppImage, Flatpak).

## In short

Ant Renamer Qt does not collect, store on a server, sell or share any personal data. It has no account, no advertising, no analytics and no tracking. Everything it does happens on your computer.

## What the program keeps on your computer

- Your **settings**, in `antrenamer-qt.ini` (in your user profile, or next to the program in portable mode).
- The **undo history** (names, folders and dates of the last renamings, so that you can undo them), in `antrenamer-qt-history.json` next to the settings. *Clear the history* in the History window deletes it.
- A **log file**, only if you turn on *Save log to file* in the options, in the place you choose.
- The **batches** (`.arb` files) that you save yourself.

These files stay on your computer. The author never receives them. The program reads and renames the files you add to it, with your own rights, and reads the tags inside them (ID3, EXIF, IPTC, XMP, EPUB) only to build the new names. Nothing of that content is sent anywhere.

To remove everything, uninstall the program and delete its settings folder (`%APPDATA%\AntRenamerQt` on Windows, `~/.local/share/AntRenamerQt` on Linux, or the program folder in portable mode).

## The network

The program does not use the network, with one exception: the **check for a new version**.

- It is **off by default**. It only runs if you tick *Look for a new version at start* (Options > Display) or press *Check for updates* in the About window.
- When it runs, the program asks `api.github.com` for the list of releases of this project (once a day at most when it is automatic). The request carries the name and the version of the program (`AntRenamerQt/<version>`) and nothing else about you or your files.
- As for any visit to a web site, GitHub sees the IP address of your connection and handles it under its own [privacy statement](https://docs.github.com/site-policy/privacy-policies/github-general-privacy-statement).
- If GitHub cannot be reached, nothing happens and the program works as usual.
- The Flatpak package has no network access at all, and the check is hidden there.

The help window can open a link in your web browser when you click it. The site you reach is then subject to its own policy.

## Microsoft Store

If you install the program from the Microsoft Store, Microsoft handles your purchase account and the diagnostic data of the Store according to its own [privacy statement](https://privacy.microsoft.com/privacystatement). The author does not receive any of it, only the figures that the Store shows to every publisher (number of downloads and crash reports, if the Store provides them).

## Children

The program is a file renaming tool, with no account and no data collected, and is suitable for all ages.

## Changes

If this policy changes, the new version is published in this file and the date above is updated. The history of the changes is in the Git repository of the project.

## Contact

Questions about privacy: [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr), or an [issue](https://github.com/morfredus/ant-renamer-qt/issues) on GitHub.

Ant Renamer Qt is published by Frédéric Biron ([morfredus](https://github.com/morfredus)), under the GPL v2 or later.
