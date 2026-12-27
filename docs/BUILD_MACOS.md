# Trying Ant Renamer Qt on macOS (experimental)

> [!CAUTION]
> **TEST ON COPIES OF FILES ONLY. NEVER ON YOUR ORIGINALS.**
> This program renames files, and it has **never been run by a person on macOS**. Use the throwaway files of step 4,
> or copies of your own files that you can afford to lose. Do not point it at your photo library, your documents
> or a synchronized folder (iCloud Drive, Dropbox...).

Ant Renamer Qt is supported on Windows and Linux only. This page is for volunteers who have a Mac and want to help
find out whether it works there. There is no promise of macOS support.

You build the program on your own Mac, so there is **no security setting to change**: do not disable Gatekeeper.

## 1. What you need (once)

1. Apple's command line tools (compiler and git). In the Terminal:

   ```sh
   xcode-select --install
   ```

2. [Homebrew](https://brew.sh): follow the instructions of its home page.
3. CMake and Qt (a large download):

   ```sh
   brew install cmake qt
   ```

## 2. Get the code and build

```sh
git clone -b port/macos https://github.com/morfredus/ant-renamer-qt.git
cd ant-renamer-qt
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build --parallel
```

## 3. Run the automatic tests, then the program

```sh
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
```

```sh
./build/app/antrenamer-qt
```

It runs from the `build` folder: nothing is installed.

## 4. Create the test files

```sh
sh scripts/macos/make-test-files.sh
```

This creates the folder `~/antrenamer-test`, with one subfolder per test. To start again, delete that folder and run
the command again.

## 5. What to test

> [!CAUTION]
> **Only the files of `~/antrenamer-test`, or copies.**

The program has three pages: **Files** (the list), **Actions** (how to rename) and **Log** (what happened).
For each test: empty the list (**Remove all**), add the files (**Add files** or **Add folders**), choose the action,
check the preview, click **Go**, then look at the folder in the Finder. Keyboard shortcuts written Ctrl in the help
are usually Cmd on a Mac, and F keys may need the fn key: the buttons are enough.

| # | Folder | What to do | Expected |
|---|---|---|---|
| 1 | `basic` | Action **String replacement**: search `holiday`, replace by `trip`. **Go** | `trip_001.txt`, `trip_002.txt`, `trip_003.txt` |
| 2 | `basic` | **Undo** | the three `holiday_...` names are back |
| 3 | `basic` | Action **Enumeration**, mask `photo_%num%%ext%`, 3 digits | `photo_001.txt` to `photo_003.txt` |
| 4 | `case` | Action **Change case**, all upper. **This is the most important test** | `ALPHA.txt`, `BRAVO.txt`, `CHARLIE.txt`, no error in the Log |
| 5 | `case` | **Undo** | the lower case names are back |
| 6 | `collision` | Action **Names from a list**, two lines: `same.txt` and `same.txt` | one file renamed, the other refused (red line), **both files still there** |
| 7 | `sidecar` | Add **only** `IMG_0001.jpg`. **String replacement**: `IMG` by `Trip` | `Trip_0001.jpg`, `Trip_0001.CR2` and `Trip_0001.xmp` |
| 8 | `accents` | **Change case**, all upper | `ÉTÉ À NOËL.txt`, readable, no strange characters |
| 9 | `folders` | **Add folders**, choose to add the folder itself. **String replacement**: `holiday` by `trip` | the folder is `trip_folder`, `inside.txt` is still in it |
| 10 | `basic` | Rename something, **quit**, start again, open **History** and undo | the old names are back |

Also worth a look:

- Drag files and a folder from the Finder onto the window.
- **Help**: the pages and their pictures show.
- **Options**: change the language, switch between light and dark theme, then quit and start again: the choice is kept.
- With copies of real photos: action **EXIF / IPTC / XMP** (a mask with `DateTimeOriginal`), and right-click in the
  list, **Set dates from EXIF...**.
- Start the program a second time while it is open.
- Anything that looks wrong: cut off texts, menus in the wrong place, buttons that do nothing, crashes.

The **Portable mode** option and the Explorer menu are not meant for macOS: no need to test them.

## 6. Send your results

Answer in the discussion that brought you here (or open an
[issue](https://github.com/morfredus/ant-renamer-qt/issues)) with this text filled in. A partial report is useful too.

```text
Mac model and processor (Apple menu > About This Mac):
macOS version:
Qt version (brew list --versions qt):
Commit (git rev-parse --short HEAD):

Build: OK / error (paste the last lines)
Automatic tests: OK / failed (paste the output)

Tests 1 to 10: OK / KO, with what happened for each KO
1:
2:
3:
4:
5:
6:
7:
8:
9:
10:

Other remarks, screenshots welcome:
```

## 7. Clean up

Delete the folders `ant-renamer-qt` and `~/antrenamer-test`. The settings and the history of the program are in
`~/Library/Application Support/AntRenamerQt`. CMake and Qt can be removed with `brew uninstall cmake qt`.

Thank you!
