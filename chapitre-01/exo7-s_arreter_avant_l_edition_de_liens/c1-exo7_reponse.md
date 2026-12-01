La commande `clang++ -c c1-exo7_main.cpp` produit un fichier objet, généralement `c1-exo7_main.o` (l'extension peut varier selon le système). Ce fichier contient le code machine compilé, mais ce n'est pas encore un programme exécutable.

Tenter de lancer directement le fichier objet échoue : il n'a pas été lié avec les bibliothèques et le code de démarrage nécessaires à un exécutable. L'option `-c` demande au compilateur de s'arrêter avant l'étape d'édition de liens.

Pour obtenir un exécutable, il faut relancer la compilation sans `-c`, par exemple `clang++ c1-exo7_main.cpp -o bonjour`, puis lancer `./bonjour`.