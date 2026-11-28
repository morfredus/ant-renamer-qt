# Politique de confidentialité

([English version](PRIVACY.md))

Dernière mise à jour : 2026-11-28. Elle s'applique à Ant Renamer Qt, quelle que soit la façon de l'obtenir (installeur, zip portable, Microsoft Store, `.deb`, AppImage, Flatpak).

## En bref

Ant Renamer Qt ne collecte, ne stocke sur un serveur, ne vend et ne partage aucune donnée personnelle. Il n'a ni compte, ni publicité, ni statistiques, ni suivi. Tout ce qu'il fait se passe sur votre ordinateur.

## Ce que le programme conserve sur votre ordinateur

- Vos **réglages**, dans `antrenamer-qt.ini` (dans votre profil utilisateur, ou à côté du programme en mode portable).
- L'**historique d'annulation** (noms, dossiers et dates des derniers renommages, pour pouvoir les annuler), dans `antrenamer-qt-history.json` à côté des réglages. *Effacer l'historique* dans la fenêtre Historique le supprime.
- Un **fichier de journal**, seulement si vous activez l'enregistrement du journal dans un fichier dans les options, à l'endroit que vous choisissez.
- Les **lots** (fichiers `.arb`) que vous enregistrez vous-même.

Ces fichiers restent sur votre ordinateur. L'auteur ne les reçoit jamais. Le programme lit et renomme les fichiers que vous lui ajoutez, avec vos propres droits, et lit les étiquettes qu'ils contiennent (ID3, EXIF, IPTC, XMP, EPUB) uniquement pour fabriquer les nouveaux noms. Rien de ce contenu n'est envoyé ailleurs.

Pour tout supprimer, désinstallez le programme et supprimez son dossier de réglages (`%APPDATA%\AntRenamerQt` sous Windows, `~/.local/share/AntRenamerQt` sous Linux, ou le dossier du programme en mode portable).

## Le réseau

Le programme n'utilise pas le réseau, sauf pour une chose : la **recherche d'une nouvelle version**.

- Elle est **désactivée par défaut**. Elle ne se lance que si vous cochez *Rechercher une nouvelle version au démarrage* (Options > Affichage) ou si vous cliquez sur *Rechercher les mises à jour* dans la fenêtre À propos.
- Quand elle se lance, le programme demande à `api.github.com` la liste des versions de ce projet (une fois par jour au plus quand elle est automatique). La requête contient le nom et la version du programme (`AntRenamerQt/<version>`) et rien d'autre sur vous ou sur vos fichiers.
- Comme pour toute visite d'un site web, GitHub voit l'adresse IP de votre connexion et la traite selon sa propre [déclaration de confidentialité](https://docs.github.com/site-policy/privacy-policies/github-general-privacy-statement).
- Si GitHub est injoignable, il ne se passe rien et le programme fonctionne comme d'habitude.
- Le paquet Flatpak n'a aucun accès au réseau, et la recherche y est masquée.

La fenêtre d'aide peut ouvrir un lien dans votre navigateur quand vous cliquez dessus. Le site atteint dépend alors de sa propre politique.

## Microsoft Store

Si vous installez le programme depuis le Microsoft Store, Microsoft gère votre compte et les données de diagnostic du Store selon sa propre [déclaration de confidentialité](https://privacy.microsoft.com/privacystatement). L'auteur n'en reçoit rien, hormis les chiffres que le Store montre à tous les éditeurs (nombre de téléchargements et rapports de plantage, si le Store les fournit).

## Enfants

Le programme est un outil de renommage de fichiers, sans compte et sans donnée collectée, adapté à tous les âges.

## Modifications

Si cette politique change, la nouvelle version est publiée dans ce fichier et la date ci-dessus est mise à jour. L'historique des modifications se trouve dans le dépôt Git du projet.

## Contact

Questions sur la confidentialité : [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr), ou une [issue](https://github.com/morfredus/ant-renamer-qt/issues) sur GitHub.

Ant Renamer Qt est publié par Frédéric Biron ([morfredus](https://github.com/morfredus)), sous licence GPL v2 ou ultérieure.
