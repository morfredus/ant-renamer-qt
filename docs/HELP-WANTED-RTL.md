# Help wanted: right-to-left translations

French version: [HELP-WANTED-RTL_fr.md](HELP-WANTED-RTL_fr.md). Full translation guide: [TRANSLATING.md](TRANSLATING.md).

Ant Renamer Qt 3.6 mirrors its interface for right-to-left languages, but **no translation exists yet** for Persian or Urdu. Arabic, translated by Ds1s1 ([ds1s1s1](https://github.com/ds1s1s1)), ships since 3.6.1-beta.1. For Hebrew, John Sunday translated a first part; the rest comes from an online translator and needs proofreading. Whatever the language, please reply first in [discussion 101](https://github.com/morfredus/ant-renamer-qt/discussions/101), so that nobody translates the same sections twice. If you read one of these languages, you can help without Git, without a pull request and without compiling anything.

## What you do

1. Download the template of your language from [`docs/translation-templates/`](translation-templates/): `Arabic.lng`, `Hebrew.lng`, `Persian.lng` or `Urdu.lng`. It is a text file with the English texts, already marked as right-to-left.
2. Open it in a text editor that saves **UTF-8** (VS Code, Notepad++). Do not use Word.
3. Replace the English values (`Caption="..."`, `Hint="..."`, `Text="..."`, `Value="..."`) by your translation. Change nothing else.
4. In the header at the top, put your name after `Authors=` (it is shown in the program and in the credits).
5. Send the file as an **attachment to a reply** in [discussion 101](https://github.com/morfredus/ant-renamer-qt/discussions/101) (in a zip file if GitHub refuses the `.lng` file), or by e-mail to ant-renamer-qt@morfredus.fr (no GitHub account needed), and say which language it is. A partial translation is welcome: texts you leave in English simply stay in English.

## What to leave alone

- Element names, `Name=` and `Index=` attributes, quotes around values.
- Tags such as `%name%`, `%ext%`, `%num%`, `%1`, and date letters like `yyyy`.
- Codes such as `<BR>` and `<LINK>...</LINK>` (the text between `LINK` codes must be exactly the translated name of the action it points to).
- A space at the start or end of a text: keep it as in English.

The `|` character in some hints separates parts of a text; keep it. More details in [TRANSLATING.md](TRANSLATING.md), section 4.

## Test it (optional, but very useful)

1. Download the **portable** version of the program from the [latest release](https://github.com/morfredus/ant-renamer-qt/releases/latest) and unzip it.
2. Put your file in its `Languages` folder.
3. Next to the program, create a file `antrenamer-qt.ini` containing the line `language=Arabic` (the file name without `.lng`).
4. Start the program and look at every page: Files, Actions, Log, Options. If you can, send 3 screenshots with your file (Files, Actions, Options).

## What to check on a right-to-left interface

- Mixed text (paths, `%name%` tags, numbers, extensions) shows in the right order.
- Lists, menus, tabs and buttons are mirrored, and nothing is cut off.
- Punctuation and quotation marks follow the usual typography of your language.

If something looks wrong in the layout (not in the text), say so in the discussion: that is a program bug, not your mistake.

## And then

We add your file to the program, credit you (file header, About window, help credits) and mention the new language in the release notes. A native reader to review a translation is as welcome as a translator.
