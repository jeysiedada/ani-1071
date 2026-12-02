La copie de départ contient deux points-virgules : celui qui termine la déclaration de `calculer` et celui qui termine le `return`. En les retirant tous les deux, le compilateur signale deux erreurs de syntaxe sur cette petite copie.

Le premier diagnostic concerne la déclaration de `calculer`. Après avoir remis son point-virgule, il ne reste que l'erreur sur `return calculer()`. Un message a donc disparu : la première erreur provoquait aussi un diagnostic en cascade.

Le fichier `c1-exo9_main.cpp` correspond à l'étape après la remise du premier point-virgule. Le nombre et la formulation des diagnostics peuvent varier légèrement selon le compilateur.