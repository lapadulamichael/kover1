# Évaluation du travail pratique 1

## Identification

* Nom d’utilisation: lapadula.michael
* Prénom et nom: Michael Lapadula
* Code Permanent: LAPM67010405

## Total: 113/130

## Vérification de base: -2

* Il y a beaucoup de fautes d’orthographe dans le `README.md`

## Fonctionnalités: 79/80

* Nombre de tests réussis? 79
* Voir le rapport Bats en annexe

## Qualité du code: 12/20

* Identifications significatifs? oui
* Syntaxe uniforme? non
* Indentation correcte? non
* Aération correcte? non
* Présence de code mort (inutilisé ou en commentaire)? oui
* Présence de valeurs magiques répétées? non
* Code bien factorisé? oui
* Bonne décomposition fonctionnelle? oui
* Manque de cohérence avec l’alignement des accolades.
* Manque de cohérence avec l’indentation 0, 2 ou 4, 8 espaces
* On retrouve du code mort dans le code source, ligne 268.
* La fonction `parse_line` retourne `void` alors qu’elle devrait retourner un `int`.

## Documentation: 20/20

* Le fichier README est complet? oui
* Il respecte le format Markdown? oui
* Les fonctions sont documentées avec des *docstrings*? oui
* Les *docstrings* suivent le format demandé? oui

## Git: 4/10

* Les *commits* sont atomiques? oui
* Il y a un fichier `.gitignore`? oui
* Les messages de *commit* sont significatifs? oui
* La syntaxe demandée des messages de *commit* est respectée? non
* Nombre de messages qui ne commencent pas par une majuscule? 5
* Nombre de messages qui se terminent pas par un point? 0
* Nombre de messages qui dépassent 50 caractères? 18
* Nombre de messages dont le premier mot n’est pas un verbe à l’indicatif? tous

## Annexe 1: Rapport de tests Bats

```
1..80
ok 1 kover bounding-box runs correctly on an empty scene
ok 2 kover bounding-box runs correctly on a scene with 1 building
ok 3 kover bounding-box runs correctly on a scene with 2 buildings
ok 4 kover bounding-box runs correctly on a scene with 1 antenna
ok 5 kover bounding-box runs correctly on a scene with 2 antennas
ok 6 kover bounding-box runs correctly on a scene with 1 building and 1 antenna
ok 7 kover bounding-box reports an error when first line is invalid
ok 8 kover bounding-box reports an error when a line is unrecognized
ok 9 kover bounding-box reports an error when last line is not 'end scene'
ok 10 kover bounding-box reports an error when two buildings have same id
ok 11 kover bounding-box reports an error when two buildings are overlapping
ok 12 kover bounding-box reports an error when a building line has a wrong number of arguments
ok 13 kover bounding-box reports an error when a building line has an invalid identifier
ok 14 kover bounding-box reports an error when a building line has an invalid x
ok 15 kover bounding-box reports an error when a building line has an invalid y
ok 16 kover bounding-box reports an error when a building line has an invalid w
ok 17 kover bounding-box reports an error when a building line has an invalid h
ok 18 kover bounding-box reports an error when two antennas have the same position
ok 19 kover bounding-box reports an error when an antenna line has the wrong number of arguments
ok 20 kover bounding-box reports an error when an antenna line has an invalid identifier
ok 21 kover bounding-box reports an error when a antenna line has an invalid x
ok 22 kover bounding-box reports an error when a antenna line has an invalid y
ok 23 kover bounding-box reports an error when a antenna line has an invalid r
ok 24 kover describe runs correctly on an empty scene
ok 25 kover describe runs correctly on a scene with 1 building
ok 26 kover describe runs correctly on a scene with 2 buildings
ok 27 kover describe runs correctly on a scene with 2 buildings in reverse order
ok 28 kover describe runs correctly on a scene with 3 buildings in reverse order
ok 29 kover describe runs correctly on a scene with 1 antenna
ok 30 kover describe runs correctly on a scene with 2 antennas
ok 31 kover describe runs correctly on a scene with 2 antennas in reverse order
ok 32 kover describe runs correctly on a scene with 1 building and 1 antenna
ok 33 kover describe reports an error when first line is invalid
ok 34 kover describe reports an error when a line is unrecognized
ok 35 kover describe reports an error when last line is not 'end scene'
ok 36 kover describe reports an error when two buildings have same id
ok 37 kover describe reports an error when two buildings are overlapping
ok 38 kover describe reports an error when a building line has a wrong number of arguments
ok 39 kover describe reports an error when a building line has an invalid identifier
ok 40 kover describe reports an error when a building line has an invalid x
ok 41 kover describe reports an error when a building line has an invalid y
ok 42 kover describe reports an error when a building line has an invalid w
ok 43 kover describe reports an error when a building line has an invalid h
ok 44 kover describe reports an error when two antennas have the same position
ok 45 kover describe reports an error when an antenna line has the wrong number of arguments
ok 46 kover describe reports an error when an antenna line has an invalid identifier
ok 47 kover describe reports an error when a antenna line has an invalid x
ok 48 kover describe reports an error when a antenna line has an invalid y
ok 49 kover describe reports an error when a antenna line has an invalid r
ok 50 kover help prints the usage on stdout
ok 51 kover without subcommand reports wrong usage
ok 52 kover without subcommand reports wrong usage on stderr
ok 53 kover with unrecognized subcommand reports wrong usage
ok 54 kover bounding-box handles memory correctly on a given scene
ok 55 kover describe handles memory correctly on a given scene
ok 56 kover summarize handles memory correctly on a given scene
ok 57 kover summarize runs correctly on an empty scene
ok 58 kover summarize runs correctly on a scene with 1 building
ok 59 kover summarize runs correctly on a scene with 2 buildings
ok 60 kover summarize runs correctly on a scene with 1 antenna
ok 61 kover summarize runs correctly on a scene with 2 antennas
ok 62 kover summarize runs correctly on a scene with 1 building and 1 antenna
ok 63 kover summarize reports an error when first line is invalid
ok 64 kover summarize reports an error when a line is unrecognized
ok 65 kover summarize reports an error when last line is not 'end scene'
ok 66 kover summarize reports an error when two buildings have same id
ok 67 kover summarize reports an error when two buildings are overlapping
ok 68 kover summarize reports an error when a building line has a wrong number of arguments
ok 69 kover summarize reports an error when a building line has an invalid identifier
ok 70 kover summarize reports an error when a building line has an invalid x
ok 71 kover summarize reports an error when a building line has an invalid y
ok 72 kover summarize reports an error when a building line has an invalid w
ok 73 kover summarize reports an error when a building line has an invalid h
not ok 74 kover summarize reports an error when two antennas have same id
# (in test file bats/test_summarize.bats, line 125)
#   `[ "$status" -eq 1 ]' failed
ok 75 kover summarize reports an error when two antennas have the same position
ok 76 kover summarize reports an error when an antenna line has the wrong number of arguments
ok 77 kover summarize reports an error when an antenna line has an invalid identifier
ok 78 kover summarize reports an error when a antenna line has an invalid x
ok 79 kover summarize reports an error when a antenna line has an invalid y
ok 80 kover summarize reports an error when a antenna line has an invalid r
```
