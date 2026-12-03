# Démonstration — mesurer le coût des étapes

Les mesures doivent être prises sur le même ordinateur, avec le même compilateur et les mêmes options. Voici deux sources de départ.

`simple.cpp` :

```cpp
int main() {}
```

`dix_entetes.cpp` :

```cpp
#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
int main() { return 0; }
```

Sous PowerShell, chronométrer chaque commande séparément :

```powershell
$tSimpleE = (Measure-Command { clang++ -std=c++17 -E .\simple.cpp -o NUL }).TotalMilliseconds
$tSimpleC = (Measure-Command { clang++ -std=c++17 -c .\simple.cpp -o .\simple.obj }).TotalMilliseconds
$tSimpleComplet = (Measure-Command { clang++ -std=c++17 .\simple.cpp -o .\simple.exe }).TotalMilliseconds
$tEntetesE = (Measure-Command { clang++ -std=c++17 -E .\dix_entetes.cpp -o NUL }).TotalMilliseconds
$tEntetesC = (Measure-Command { clang++ -std=c++17 -c .\dix_entetes.cpp -o .\dix_entetes.obj }).TotalMilliseconds
$tEntetesComplet = (Measure-Command { clang++ -std=c++17 .\dix_entetes.cpp -o .\dix_entetes.exe }).TotalMilliseconds
$tSimpleE, $tSimpleC, $tSimpleComplet, $tEntetesE, $tEntetesC, $tEntetesComplet
```

| Source | Prétraitement `-E` (ms) | Compilation seule `-c` (ms) | Compilation complète (ms) |
|---|---:|---:|---:|
| `simple.cpp` | à relever | à relever | à relever |
| `dix_entetes.cpp` | à relever | à relever | à relever |

Si `clang++` n'est pas installé, remplacer les six occurrences par `g++` et indiquer ce compilateur dans le compte rendu.

Les mesures exactes dépendent du compilateur, de sa version, de la machine et des tâches en cours. Aucun compilateur C++ n'étant disponible dans l'environnement où cette réponse a été préparée, les six valeurs doivent être relevées localement.

Les en-têtes standards augmentent fortement le travail de prétraitement, car leurs contenus et dépendances sont développés. La compilation seule inclut elle aussi le prétraitement ; la compilation complète ajoute l'édition de liens. L'étape dominante doit être déterminée à partir des temps relevés : ne pas confondre la commande complète, qui cumule plusieurs étapes, avec le coût isolé de chacune.