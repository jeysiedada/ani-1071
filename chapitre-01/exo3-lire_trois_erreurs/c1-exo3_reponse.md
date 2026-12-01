# Compte rendu — les trois erreurs

Le fichier `c1-exo3_main.cpp` fourni est la version corrigée. Les essais ci-dessous partent de cette version et introduisent une seule faute à la fois. Les diagnostics sont ceux attendus avec `clang++` ; leur mise en forme et les numéros de colonne peuvent varier selon la version du compilateur.

## 1. Point-virgule retiré

Faute introduite : supprimer le `;` à la fin de la ligne 4 (`printf("Dada Jeysie\n")`).

Message Clang attendu : `error: expected ';' after expression`.

La ligne généralement signalée est la ligne 5, où commence le deuxième `printf`. La ligne réellement fautive est la ligne 4 : l'instruction précédente n'a pas été terminée. C'est une erreur de syntaxe détectée par le compilateur pendant la compilation ; l'édition de liens et l'exécution n'ont pas lieu.

## 2. `Printf` à la place de `printf`

Faute introduite : remplacer `printf` par `Printf` à la ligne 4.

Message Clang attendu : `error: use of undeclared identifier 'Printf'; did you mean 'printf'?`.

La ligne signalée et la ligne fautive sont toutes deux la ligne 4. C++ distingue les majuscules des minuscules : `Printf` est un autre identifiant, qui n'a pas été déclaré. Le compilateur le détecte pendant l'analyse des noms à la compilation ; l'édition de liens et l'exécution n'ont pas lieu.

## 3. En-tête `<cstdio>` retiré

Faute introduite : supprimer `#include <cstdio>` à la ligne 1, sans modifier les appels.

Message Clang attendu : `error: use of undeclared identifier 'printf'`.

La ligne signalée est la ligne 4, première utilisation de `printf`. La ligne réellement fautive est la ligne 1, car elle supprimait la déclaration apportée par l'en-tête. Le préprocesseur traite le fichier sans cette inclusion ; c'est ensuite le compilateur qui signale l'identifiant inconnu pendant la compilation. L'édition de liens et l'exécution n'ont pas lieu.