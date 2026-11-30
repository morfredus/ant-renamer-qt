# Contributing to Ant Renamer Qt

Thank you for your interest. ([Version française](CONTRIBUTING_fr.md))

## Before you start

- **Bug, idea or question?** Open an [issue](https://github.com/morfredus/ant-renamer-qt/issues) (bugs, feature requests) or start a [discussion](https://github.com/morfredus/ant-renamer-qt/discussions) (questions, ideas). Please do not report Ant Renamer Qt problems to the author of the original program. No GitHub account? Write to [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr).
- **Bug, idea or question?** Open an [issue](https://github.com/morfredus/ant-renamer-qt/issues) (bugs, feature requests) or start a [discussion](https://github.com/morfredus/ant-renamer-qt/discussions) (questions, ideas). Please do not report Ant Renamer Qt problems to the author of the original program. No GitHub account? Write to [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr).
- **Bigger change?** Talk about it first in an issue, so nobody works on something that will not be merged.
- Issues and pull requests can be written in English or in French.

## Get the code and build it

Everything about building, testing and packaging is in [docs/BUILDING.md](docs/BUILDING.md). In short:

```bash
cmake --preset linux && cmake --build --preset linux      # or --preset mingw on Windows (MSYS2)
ctest --test-dir build --output-on-failure
```

To understand where things are and how a renaming runs, read [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md). The engine (`core/`) has no user interface and is covered by `tests/test_core.cpp`; the interface is in `app/`.

## Making a change

1. Fork the repository and create a branch from the right base. The branches of the repository follow a convention: `fix/X.Y.Z` holds corrections only, `dev/X.Y.0` holds the features of the next minor version, `test/...` is for trials. A **new feature** goes to the current `dev/X.Y.0` branch (the highest one in the list of branches); a **correction** goes to `main`. Not sure? Ask in the issue.
2. Keep the change focused: one subject per pull request.
3. Format the C++ files with `clang-format -i` (the rules are in `.clang-format`: 4 spaces, braces on every `if`/`else`/loop, 130 columns; `.editorconfig` covers the other files). Comments are in English everywhere (code, CMake, scripts, workflow), no `TODO`/`FIXME`/`HACK` marker in the code, and the build must stay free of warnings (`-Wall -Wextra -Wshadow` are on, and `clang-tidy` runs in the CI: see [docs/BUILDING.md](docs/BUILDING.md)). For the rest, follow the surrounding code (naming, comment density, idioms).
3. Format the C++ files with `clang-format -i` (the rules are in `.clang-format`: 4 spaces, braces on every `if`/`else`/loop, 130 columns; `.editorconfig` covers the other files). Comments are in English everywhere (code, CMake, scripts, workflow), no `TODO`/`FIXME`/`HACK` marker in the code, and the build must stay free of warnings (`-Wall -Wextra -Wshadow` are on, and `clang-tidy` runs in the CI: see [docs/BUILDING.md](docs/BUILDING.md)). For the rest, follow the surrounding code (naming, comment density, idioms).
4. Add or update a test when the engine changes (`tests/test_core.cpp`): a new case that fails without your fix is the best proof that it works.
5. Run the tests (`ctest`) before you open the pull request; the GitHub workflow builds on Linux and Windows and runs them too.
6. Add a line under `## [Unreleased]` in [CHANGELOG.md](CHANGELOG.md) (Added, Changed or Fixed). Version numbers are given by the maintainer when a release is made: do not change `VERSION`.
7. If the change is visible to users, add a line to `docs/WHATS_NEW.md` and `docs/WHATS_NEW_fr.md` (under the "Upcoming" / "À venir" section at the top; it takes the version number when released) and update the help pages and the guides when they describe the behaviour. If you do not write French, say so in the pull request and the maintainer will take care of the French texts. The help exists in English and French only, and both are always complete: when you change a help page, update the French page too (or say so in the pull request). See [docs/TRANSLATING.md](docs/TRANSLATING.md), section 8.
7. If the change is visible to users, add a line to `docs/WHATS_NEW.md` and `docs/WHATS_NEW_fr.md` (under the "Upcoming" / "À venir" section at the top; it takes the version number when released) and update the help pages and the guides when they describe the behaviour. If you do not write French, say so in the pull request and the maintainer will take care of the French texts. The help exists in English and French only, and both are always complete: when you change a help page, update the French page too (or say so in the pull request). See [docs/TRANSLATING.md](docs/TRANSLATING.md), section 8.

## How to...

**Add an action (a 15th type).**
1. `core/ren_actions.h`: add the value at the **end** of `enum class ActionType` (the numbers are those of the original and are the row numbers of the list on screen) and declare `class ActionXxx : public Action` with its fields, `description`, `makeNewName`, `save`, `load` (and `getTag` / `init` if needed).
2. `core/ren_actions.cpp`: implement them, add the XML tag to the `kNames` table and the type to `ActionList::create`.
3. `app/actionpanel.cpp`: add the page in `buildPages` (the order of the pages is the type index), then one `bind(control, &Action::member)` per control right after it is created (`bindFn` when the control does not map straight onto the member).
3. `app/actionpanel.cpp`: add the page in `buildPages` (the order of the pages is the type index), then one `bind(control, &Action::member)` per control right after it is created (`bindFn` when the control does not map straight onto the member).
4. Add the English texts in the code and their translations in the `.lng` files (`app/Languages/`).
5. Add a case to `tests/test_core.cpp`. `tests/test_panel.cpp` catches a forgotten `setFromAction`.
6. Documentation: help pages (`app/help/actions_*.md`), `docs/USER_GUIDE*.md`, `docs/WHATS_NEW*.md`, `CHANGELOG.md`.

**Add a setting to an existing action.** A field in the class (with its default), `save` / `load` (an XML attribute; use the default when it is missing so older batches still load), the use in `makeNewName`, the control in `buildPages` with its `bind(...)` (one call serves both directions: panel to action and back), the text in the `.lng` files, a case in `test_core.cpp`.
**Add a setting to an existing action.** A field in the class (with its default), `save` / `load` (an XML attribute; use the default when it is missing so older batches still load), the use in `makeNewName`, the control in `buildPages` with its `bind(...)` (one call serves both directions: panel to action and back), the text in the `.lng` files, a case in `test_core.cpp`.

**Add a program option.** A field in `AppOptions` (`app/appsettings.h`), its name in the `KEYS` macro (`app/appsettings.cpp`), the control in `OptionsDialog` (`app/dialogs.cpp`); if the engine needs it, a field in `ren::Options` and the copy in `applyToCore()`.

**Add an EXIF, IPTC or XMP tag.** A line in the matching table (`tagNames`, `iptcNames`, `xmpProps` in `core/ren_exif.cpp`), the help page of the tags, and a test with a synthetic file in `test_core.cpp`.

**Add a sidecar type.** Add the extension to `sidecarExtensions()` (or `rawExtensions()` for a RAW format) in `core/ren_exif.cpp`: finding the candidates, moving, reverting and skipping the sidecars that are in the list all follow from it.
**Add a sidecar type.** Add the extension to `sidecarExtensions()` (or `rawExtensions()` for a RAW format) in `core/ren_exif.cpp`: finding the candidates, moving, reverting and skipping the sidecars that are in the list all follow from it.

**Add a source file.** Add the `.cpp` to `add_library(rencore ...)` (engine) or to `set(SRC ...)` in `app/CMakeLists.txt`: the lists of sources are written by hand, nothing is detected automatically. A forgotten file shows up as an "undefined reference" at link time. If `test_panel` also needs it, add it to its list too.

**Add a language or fix a translation.** Follow [docs/TRANSLATING.md](docs/TRANSLATING.md). Edit or add a `.lng` file in `app/Languages/`. For the help (English and French only today), add the `_<code>.md` pages and the `toc_<code>.md`, and declare the code in `helpLanguageCode()` (`app/lngtranslator.cpp`).
**Add a language or fix a translation.** Follow [docs/TRANSLATING.md](docs/TRANSLATING.md). Edit or add a `.lng` file in `app/Languages/`. For the help (English and French only today), add the `_<code>.md` pages and the `toc_<code>.md`, and declare the code in `helpLanguageCode()` (`app/lngtranslator.cpp`).

## Things to know

- **Path separators.** On Windows `\` and `/` live together in the engine (on Linux only `/` is a separator). Normalise paths before comparing two of them.
- **Threads.** The engine runs in a worker thread (`RenWorker`). The interface must only read the `Snapshot` copies it receives, never a `File` while a renaming runs. The rows of the lists keep the `id()` of their `File` or `Action`, never a pointer: use `FileList::byId` / `ActionList::byId`, which return `nullptr` for something that was removed.
- **A batch renames for real at each action**, not once at the end. Each action is a pass of the `Journal`, so Undo goes back pass after pass (50 passes at most, strictly in order inside a session; a session is one run of the program, and the history is kept in `antrenamer-qt-history.json` between two runs).
- **Threads.** The engine runs in a worker thread (`RenWorker`). The interface must only read the `Snapshot` copies it receives, never a `File` while a renaming runs. The rows of the lists keep the `id()` of their `File` or `Action`, never a pointer: use `FileList::byId` / `ActionList::byId`, which return `nullptr` for something that was removed.
- **A batch renames for real at each action**, not once at the end. Each action is a pass of the `Journal`, so Undo goes back pass after pass (50 passes at most, strictly in order inside a session; a session is one run of the program, and the history is kept in `antrenamer-qt-history.json` between two runs).
- **Translations.** The English text in the code must be identical to an entry of `English.lng` to be translated, otherwise it stays in English. `ANTREN_MISSING=1` lists the texts without translation.
- **Line endings.** Every text file is LF, in the repository and in the working tree (`.gitattributes`). If your editor or a script writes CRLF, Git converts it back, but fix the tool when you can. Encodings are not touched: the help pages and the `.lng` files keep theirs, so do not re-save them with another encoding.

## License

Ant Renamer Qt is released under the GPL v2 or later, like the original program. By contributing you agree that your contribution is distributed under the same license.
