# Un programme sans bibliothèque

Programme minimal demandé :

```cpp
int main() { return 7; }
```

Compilez-le puis vérifiez son code de sortie. Sous Unix :

```sh
clang++ minimal.cpp -o minimal
./minimal
 echo $?
```

Sous Windows `cmd.exe` :

```bat
clang++ minimal.cpp -o minimal.exe
minimal.exe
 echo %ERRORLEVEL%
```

Le code de sortie affiché est `7`.

Pour comparer la taille, compilez aussi le programme précédent qui affiche « Bonjour », puis comparez les deux exécutables (par exemple avec `ls -l minimal bonjour` sous Unix ou `dir minimal.exe bonjour.exe` sous Windows). Les tailles exactes dépendent du compilateur, de ses options et du système : le programme minimal reste un exécutable, pas seulement les quelques caractères de son code source.

Même sans `#include` ni appel explicite à une fonction, le compilateur et l'éditeur de liens ajoutent les éléments nécessaires au format exécutable et au démarrage du programme, notamment le code de démarrage qui prépare l'exécution puis appelle `main`. Pour « Bonjour », il faut en plus le texte et l'appel à la bibliothèque d'affichage. Une partie des bibliothèques peut être liée dynamiquement et ne se trouve alors pas entièrement dans le fichier. C'est pourquoi l'écart de taille dépend de la configuration et ne correspond pas simplement à la taille du code C++ écrit.