Commande de compilation : `clang++ -Wall -Wextra c1-exo10_main.cpp -o programme`.

Le compilateur signale que `valeurInutilisee` n'est jamais utilisée. C'est un avertissement : il attire l'attention sur du code potentiellement inutile ou révélateur d'une erreur, mais la compilation peut tout de même produire l'exécutable.

Une erreur signale un problème qui empêche le compilateur ou l'éditeur de liens de produire le résultat demandé ; la compilation échoue. Un avertissement existe pour prévenir le programmeur d'un problème possible sans arrêter systématiquement la construction du programme. Avec l'option `-Werror`, certains avertissements peuvent être traités comme des erreurs.