Compilation : `clang++ -std=c++17 -Wall c1-exo4_main.cpp -o programme`
Exécution : `./programme`, puis `echo $?` affiche `3` comme code de sortie.
Le code de sortie indique au programme appelant comment le programme lancé s'est terminé.
Par convention, `0` signifie réussite et une valeur non nulle signale un état particulier ou une erreur.
Ici, l'outil qui enchaîne les programmes peut lire `3` et décider de la suite à donner.