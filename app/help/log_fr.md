# Page "Journal"

Cette page est remplie avec le résultat du processus de renommage. Quand le renommage est terminé, la dernière ligne du journal (et la barre d'état) dit combien de fichiers ont été renommés et combien ont échoué.

![Page Journal](img/log_page_fr.png)

En plus de la barre d'outils Fichiers qui est toujours visible, une barre d'outils pour le journal est affichée :  

![Barre d'outils du journal](img/logtoolbar_fr.png)

Voici ses commandes :

- ![Filtrer](img/filter.png) Le bouton "Filtrer" fera apparaître un menu permettant de spécifier quels types d'éléments vous voulez voir dans le journal : "Succès", "Erreurs" et "Non renommés" (voir paragraphe suivant). Le filtre ne fait que masquer des lignes, rien n'est perdu : cochez à nouveau l'entrée pour les revoir.
- ![Vider](img/logclear.png) Le bouton "Vider" videra le journal.
- ![Sauver](img/save.png) Le bouton "Sauver..." ouvrira une fenêtre standard de sélection de fichier, vous permettant de choisir où sauver le contenu du journal, par défaut en fichier CSV (`.csv`, séparateur point-virgule, UTF-8) qu'Excel ou LibreOffice ouvrent avec les accents corrects : une ligne par fichier, avec les colonnes Folder, Original name, New name et Reason (raison du non-renommage), facile à filtrer ; un fichier `.log` ou `.txt` est du texte simple. L'extension est ajoutée au nom si vous n'en tapez pas : `.csv` ou `.log` selon le type de fichier choisi dans la fenêtre.
- ![Copier](img/copy.png) Le bouton "Copier" copiera le contenu du journal dans le presse-papiers.

Lorsqu'un fichier est renommé avec succès, une ligne est ajoutée au journal, spécifiant l'ancien et le nouveau nom du fichier. Elle est écrite en vert. Si le fichier a changé de dossier, le nouveau chemin complet est affiché. Quand une image emmène ses fichiers associés avec elle, la ligne les mentionne.

Dans le cas où le fichier n'a pas été renommé, un message en bleu est affiché. Il est causé par un nouveau nom identique à l'ancien (pas besoin de renommer le fichier), par un fichier qui ne contient pas l'information dont l'opération a besoin (pas d'info ID3 pour l'opération mp3, pas d'info EXIF pour l'opération EXIF), par une ligne vide ou la fin de la liste dans l'opération "Noms à partir d'une liste", ou si le fichier source n'existe plus (par exemple si vous l'avez déplacé manuellement). Le message indique lequel.

Quand le système refuse le renommage, une erreur en rouge est affichée. Les erreurs peuvent être causées par pas mal de choses. Par exemple, si le nouveau nom est déjà utilisé par un autre fichier, si le nom contient des caractères invalides ou si le fichier est bloqué par un programme. En général le message écrit est celui qui est retourné par le système d'exploitation.

Les messages du programme lui-même (début et fin d'un processus, liste des opérations du job, « Operation stopped by user ») sont écrits en gris. Ils sont toujours affichés, quel que soit le filtre.

Si vous cliquez sur "Annuler", les lignes du journal indiquent quels fichiers ont retrouvé leur ancien nom.

Quand vous cliquez avec le bouton droit de la souris sur le journal, un menu propose "Vider" et "Copier".

## Sauver automatiquement le journal dans un fichier {#save}

Cela peut être fait via l'option "Stocker le journal" de la [fenêtre des Options](options_fr.md#events), page "Événements". *(Ant Renamer Qt)* En ligne de commande, `--log-keep ok,error,unchanged` choisit les lignes que le fichier garde pour cette exécution (voir les [paramètres de la ligne de commande](params_fr.md#filters)).

Si cette option est activée, après le processus de renommage le contenu du journal sera stocké dans un fichier texte (encodé en UTF-8).

Ce fichier a deux colonnes (délimitées par un caractère de tabulation). La première contient un "v" pour une opération réussie, un "x" pour une erreur et une espace pour un fichier non renommé. La seconde contient le message. Les messages gris du programme ne sont pas écrits. Les lignes se terminent par CR+LF et un nouveau fichier commence par une marque d'ordre des octets UTF-8.

Si l'option "Ajouter dans le fichier existant" est aussi activée, le fichier ne sera pas écrasé : les nouveaux éléments du journal seront ajoutés à la fin. Seuls les éléments de l'exécution qui vient de se terminer sont écrits : plusieurs exécutions de suite ne se répètent donc pas. Si le fichier ne peut pas être écrit, une ligne rouge du journal le dit.

L'option "Générer un journal" de la [fenêtre des Options](options_fr.md#processing) peut être décochée pour ne pas remplir du tout le journal.
