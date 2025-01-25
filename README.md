# Travail pratique 1: Mise en place de l'application `kover`

## Format Markdown (supprimer cette section avant la remise)

N'oubliez pas de bien exploiter le format Markdown.

Sauter une ligne pour changer de paragraphe.

Mettre les noms de fichier et bout de code courts entre apostrophes inversés.
Par exemple, si vous parlez du fichier `Makefile`.

Mettre les longs bouts de code dans des blocs de code (triples apostrophes
inversés). Par exemple, vous pouvez donner un exemple de commande comme suit:

```sh
$ make
$ ls -a
```

Utiliser des listes à puces ou des énumérations le plus possible (plus agréable
à lire). Par exemple, pour décrire le contenu du projet:

* `README.md`: ce fichier
* `Makefile`: permet d'automatiser la compilation
* etc.

Bien aérer le contenu du fichier source (`README.md`). Éviter les longues
lignes dans le fichier Markdown (par exemple, limiter à 80) pour une meilleure
lisibilité avec un éditeur de texte.

## Description

Cette application nommée kover permet de créer une scene qui comprend des 
buildings et des antennes dans une zone donnée. Elle utilise l'entrée 
standard pour prendre les informations nécéssaires a la creation de cette 
scene et ensuite affiche sur la sortie standart différentes informations 
sur celle-ci. Le programme comprend des subcommandes. `help` permet d'afficher 
le manuel d'utilisation. `bounding-box` permet d'afficher les dimensions du 
plus petit rectangle qui contient tous les elements de la scene. `summarize` 
permet d'afficher un résumé des éléments qui composent la scene. `describe` 
affiche le résumé mais aussi les détailles de ces éléments.

Cette application est développée dans le cadre du cours INF3135 
(Construction et maintenance de logiciels) donné par le professeur 
Alexandre Blondin Massé a l'UQAM.

Pour plus d'information, voir le [sujet du travail](sujet.md).

## Auteur

Michael Lapadula (LAPM67010405)

## Fonctionnement

Le projet ce lance avec le fichier `kover.c`. Il faut d'abord le compiler. 
Cela peut etre fait semi-automatiquement en utilisant `Makefile`. Voici un 
exemple d'utilisation:
```sh
$ make build
```
Ensuite, si vous souhaitez saisir une serie de commandes specifique pour 
executer le programme, alors il faut il faut le faire en utilisant 
l'executable `kover` dans le `bin`. Il faut d'abord savoir que le programme 
s'execute avec 2 arguments. Le premier est l'executable (`kover`) et le 
deuxieme est une subcommande (`help`, `bounding-box`, `describe` ou 
`summarize`). Voici un exemple si l'utilisateur souhaite lancer le programme 
avec la subcommande `help`.
```sh
$ bin/kover help
```

Pour que le programme s'execute correctement avec les subcommandes 
`bounding-box`, `describe` et/ou `summarize`, il aura besoin d'une entree 
standard. L'utilisateur peut techniquement rentrer manuellement sa propre 
entree standard mais nous recommendons fortement d'utiliser `<` pour rediriger 
le contenu d'un fichier vers l'entree standard. Voici un exemple d'utilisation:
```sh
$ bin/kover describe < examples/3b2a.scene
```

## Tests

Pour lancer la suite de tests automatique, simplement utiliser la commande 
'make test' dans le répertoire principal du projet (celui avec le fichier 
`Makefile`) de cette facon:
```sh
$ make test
```

Les 78 tests automatiques se lancent et s'exécutent tous avec succes.

## Dépendances

Indiquez les dépendances du projet, avec lien officiel. Il faudrait au moins
mentionner GCC et [Bats](https://github.com/bats-core/bats-core). Utiliser une
liste à puces pour donner la liste des dépendances.

## Références

Indiquez ici les références que vous avez utilisées pour compléter le projet,
avec l'hyperlien vers la référence. Pas besoin de mentionner les diapositives
du cours, mais si vous avez eu recours à un site d'aide, un fragment de code ou
une discussion sur un forum, mentionnez-le.

## État du projet

Indiquez toutes les tâches qui ont été complétés en insérant un `X` entre les
crochets. Si une tâche n'a pas été complétée, expliquez pourquoi.

* [X] Le nom du dépôt GitLab est exactement `inf3135-251-tp1`
* [X] L'URL du dépôt GitLab est exactement (remplacer `utilisateur` par votre
  nom identifiant GitLab)
  `https://gitlab.info.uqam.ca/utilisateur/inf3135-ete2020-tp1`
* [X] Les utilisateurs `blondin_al` et `guite-vinet.julien` on accès au projet
  en mode *Maintainer*
* [X] Le dépôt GitLab est un *fork* du gabarit fourni
* [X] Le dépôt GitLab est privé
* [X] Le dépôt contient au moins un fichier `.gitignore`
* [ ] Les sections incomplètes de ce fichier (`README.md`) ont été complétées
* [X] Toutes les fonctions du fichier `kover.c` sont documentées (*docstring*)
