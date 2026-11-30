# Command-line parameters

The program does not (yet) support lots of parameters. It is not really possible to rename files by specifying all the rename parameters from the command line, but they can be given through a [saved batch file](batch_en.md).

Here is the list of supported parameters:

- `-b FileName.arb` : Loads the batch file called FileName.arb
- `-g` : Launches the renaming process after files have been added and batch file loaded
- `-x` : Quits the program after the renaming process
- `-q` : Silent mode, for scripts: no window and no dialog, the renaming starts and the program quits at the end (like `-g -x`, without the window). The exit code tells how it went: 0 everything done, 1 at least one file was not renamed because of an error, 2 nothing done (no file, no batch, batch file unreadable, or hidden files in the list). The log file of the options is still written
- `--dry-run` : Silent preview, for scripts: no window, no dialog, nothing is renamed. Each file that would change is printed on the standard output as `old path -> new name` (UTF-8). The error output gets one `Refused: path: reason` line for each file the real run would not rename (a name already used or given twice, an empty new name, a file that is gone, an action that leaves the file alone), `Skipped:` for a hidden file, and the totals (on Windows, redirect the output to a file or a pipe to read it). The exit code is the one the real run with `-q` would give: 1 when some file would fail (name already used, given twice, empty or missing), 2 when there is nothing to do or hidden files are in the list, 4 for an option that is not understood. Not with `--set-dates-from-exif`.
- `--set-dates-from-exif` : Instead of renaming, gives the files the shooting date written in their EXIF data (or XMP sidecar) as modification date, see [Set dates from EXIF](files_en.md#setdates). With `-g` or `-q` it runs at once (the parameter is the consent: no question is asked; a file with no EXIF date is left alone); alone, the window shows the table of the dates and asks first. The sidecar files follow their picture and the history can undo it.
- `--shell Path` : (Explorer context menu) adds the path to the window that is already open, or starts the program if it is not running
- Only one window at a time: a second launch shows a message and quits. Paths given alone (a file dropped on the program or its shortcut, "Open with") are added to the window that is already open. With `-g` or `-x`, the message goes to the error output and the exit code is 3.
- `--install-shell` / `--remove-shell` : adds / removes the Explorer context menu entry, then quits
- `-a` : Change the file add mode, based on the letters following the "-a" parameter:
  - `f` : Add files from filenames/paths that follow
  - `F` : Add folders that follow, or contained in folders, see examples
  - `r` : Recursive addition of folders' contents

The filenames and paths can be relative or absolute, and they can contain wildcards (\* and ?).

**Ant Renamer Qt**: the program is called `antrenamer-qt.exe` (Windows) or `antrenamer-qt` (Linux); the examples below use the Windows name; on Linux, type `antrenamer-qt`.

Here are some examples:

- `antrenamer-qt.exe -b d:\test.arb -af c:\data\*.* -g -x`  

    This will load the batch file specified, add all files contained in c:\\data folder, start renaming and then exit
- `antrenamer-qt.exe --dry-run -b d:\test.arb -af c:\data\*.* > plan.txt 2> refused.txt`  

    **Ant Renamer Qt**: the same line, checked first (in a Command Prompt): nothing is renamed, `plan.txt` gets one `old path -> new name` line for each file that would change, `refused.txt` gets the reason for each file the real run would not rename, and the totals. Look at the exit code (`echo %ERRORLEVEL%`), then run the line again with `-g -x`
- `antrenamer-qt.exe -af c:\data`  

    This will add the file called c:\\data
- `antrenamer-qt.exe -afr c:\data`  

    This will add the file called c:\\data. If it is a folder, it will add the files that it contains (recursive search)
- `antrenamer-qt.exe -aF c:\data`  

    This will add the "data" folder
- `antrenamer-qt.exe -aF c:\data\*.*`  

    This will add the folders containted in the "data" folder, but not the files
- `antrenamer-qt.exe -af c:\data\*.* c:\images\*.jpg c:\test.txt -afr c:\mp3\*.*`  

    You can combine several paths/filenames, use masks, and use different "-a" parameters in one command line

If a name is given without any "-a" parameter, it is analyzed simply: if a filename ending by ".arb" is given, it is loaded as batch file; if a folder is given, its contents is added recursively (files only, does not support wildcards, requires a full folder name).

On Windows, it is possible to add Ant Renamer Qt in the "Send to" list (in the menu that appears when you click with right mouse button on a folder in Windows Explorer). So this adds the possibility to send a folder to Ant Renamer Qt from its contextual menu, to load its content in the files list. To do that, press Windows+R, type `shell:sendto` and press Enter. A folder window should open; place there a shortcut to `antrenamer-qt.exe`.


### Choosing the files (Ant Renamer Qt) {#filters}

Once all the paths are added, the files that do not fit the filters are taken out of the list. These are the criteria of [Filter files](files_en.md#filter); every criterion that is given must hold.

- `--filter-name Masks` : keeps the names that fit one of the masks (`*` and `?`, several separated by `;`, the whole name must fit)
- `--filter-regex Expression` : keeps the names in which the regular expression is found
- `--filter-case` : compares the names with the case (by default capitals are ignored)
- `--filter-date modified|created|shot` : the date that the following parameters look at (default `modified`; `shot` is the EXIF shooting date, else the modification date)
- `--filter-from Date` / `--filter-to Date` : a period, `yyyy-MM-dd` or `yyyy-MM-ddTHH:mm[:ss]`; a date alone for `--filter-to` keeps that whole day
- `--filter-time-from HH:mm[:ss]` / `--filter-time-to HH:mm[:ss]` : a time of the day, whatever the day (from after to works across midnight)
- `--filter-min-size Size` / `--filter-max-size Size` : size limits, in bytes or with K, M, G (1K = 1024 bytes)
- `--filter-remove` : takes out the files that match the criteria and keeps the others
- `--log-keep ok,error,unchanged` : what the log file of the options keeps for this run (successes, errors, unchanged files); everything by default

A value that is not understood stops the run with exit code 4, before anything is renamed.

- `antrenamer-qt.exe -b d:\test.arb -af c:\data\*.* --filter-name "*.jpg;*.png" --filter-from 2024-05-01 -g -x`

    This will rename only the pictures dated from 1 May 2024
