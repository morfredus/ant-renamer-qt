# Aide recherchée : traductions de langues écrites de droite à gauche

English version: [HELP-WANTED-RTL.md](HELP-WANTED-RTL.md). Guide complet de traduction : [TRANSLATING_fr.md](TRANSLATING_fr.md).

Ant Renamer Qt 3.6 inverse son interface pour les langues écrites de droite à gauche, mais **aucune traduction n'existe encore** en persan ou ourdou. L'arabe, traduit par Ds1s1 ([ds1s1s1](https://github.com/ds1s1s1)), est livré depuis la 3.6.1-beta.1. Pour l'hébreu, John Sunday a traduit une première partie ; le reste vient d'un traducteur en ligne et demande à être relu. Quelle que soit la langue, répondez d'abord dans la [discussion 101](https://github.com/morfredus/ant-renamer-qt/discussions/101), pour que personne ne traduise deux fois les mêmes sections. Si vous lisez l'une de ces langues, vous pouvez aider sans Git, sans pull request et sans rien compiler.

## Ce que vous faites

1. Téléchargez le gabarit de votre langue dans [`docs/translation-templates/`](translation-templates/) : `Arabic.lng`, `Hebrew.lng`, `Persian.lng` ou `Urdu.lng`. C'est un fichier texte contenant les textes anglais, déjà marqué comme écrit de droite à gauche.
2. Ouvrez-le dans un éditeur de texte qui enregistre en **UTF-8** (VS Code, Notepad++). N'utilisez pas Word.
3. Remplacez les valeurs anglaises (`Caption="..."`, `Hint="..."`, `Text="..."`, `Value="..."`) par votre traduction. Ne changez rien d'autre.
4. Dans l'en-tête, en haut du fichier, écrivez votre nom après `Authors=` (il apparaît dans le programme et dans les crédits).
5. Envoyez le fichier **en pièce jointe d'une réponse** dans la [discussion 101](https://github.com/morfredus/ant-renamer-qt/discussions/101) (dans un zip si GitHub refuse le fichier `.lng`), ou par e-mail à ant-renamer-qt@morfredus.fr (aucun compte GitHub nécessaire), en précisant la langue. Une traduction partielle est la bienvenue : les textes laissés en anglais restent en anglais.

## Ce qu'il ne faut pas toucher

- Les noms d'éléments, les attributs `Name=` et `Index=`, les guillemets autour des valeurs.
- Les balises comme `%name%`, `%ext%`, `%num%`, `%1`, et les lettres de date comme `yyyy`.
- Les codes `<BR>` et `<LINK>...</LINK>` (le texte entre les codes `LINK` doit être exactement le nom traduit de l'action vers laquelle il pointe).
- Une espace au début ou à la fin d'un texte : gardez-la comme en anglais.

Le caractère `|` de certaines bulles d'aide sépare des parties d'un texte : gardez-le. Plus de détails dans [TRANSLATING_fr.md](TRANSLATING_fr.md), section 4.

## L'essayer (facultatif, mais très utile)

1. Téléchargez la version **portable** du programme dans la [dernière version publiée](https://github.com/morfredus/ant-renamer-qt/releases/latest) et décompressez-la.
2. Placez votre fichier dans son dossier `Languages`.
3. À côté du programme, créez un fichier `antrenamer-qt.ini` contenant la ligne `language=Arabic` (le nom du fichier sans `.lng`).
4. Lancez le programme et regardez chaque page : Fichiers, Actions, Journal, Options. Si possible, envoyez 3 captures d'écran avec votre fichier (Fichiers, Actions, Options).

## Quoi vérifier sur une interface de droite à gauche

- Les textes mélangés (chemins, balises `%name%`, nombres, extensions) s'affichent dans le bon ordre.
- Les listes, menus, onglets et boutons sont inversés, et rien n'est coupé.
- La ponctuation et les guillemets suivent la typographie habituelle de votre langue.

Si quelque chose paraît faux dans la mise en page (et non dans le texte), signalez-le dans la discussion : c'est un défaut du programme, pas une erreur de votre part.

## Ensuite

Nous ajoutons votre fichier au programme, nous vous citons (en-tête du fichier, fenêtre À propos, crédits de l'aide) et nous mentionnons la nouvelle langue dans les notes de version. Un lecteur natif pour relire une traduction est aussi bienvenu qu'un traducteur.
