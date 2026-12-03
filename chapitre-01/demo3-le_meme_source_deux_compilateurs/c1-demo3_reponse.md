# Démonstration — le même source, deux compilateurs

Compilateurs comparés : `clang++` et `g++`.

```sh
clang++ -std=c++17 -Wall -Wextra bonjour.cpp -o programme_clang
g++ -std=c++17 -Wall -Wextra bonjour.cpp -o programme_gcc
./programme_clang
./programme_gcc
wc -c programme_clang programme_gcc
```

Les deux exécutables doivent produire la même sortie pour ce programme bien défini. Le standard C++ garantit le comportement du programme conforme, pas que les compilateurs produisent des fichiers binaires identiques ni de même taille. La taille dépend notamment du compilateur, de sa version, des options, de la plateforme, de l'éditeur de liens et des bibliothèques utilisées.

Le relevé exact en octets doit être effectué sur la machine où les deux compilateurs sont installés ; aucun compilateur C++ n'est disponible dans l'environnement de préparation, donc je n'ai pas inventé de tailles.