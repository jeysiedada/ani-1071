# Où passe le temps ?

Les durées dépendent de la machine, du compilateur et de son état (notamment du cache). Il faut donc relever les mesures sur l'ordinateur utilisé et ne pas comparer des valeurs prises dans des conditions différentes. J'ai utilisé `clang++` et un programme effectuant un million d'additions ; le second fichier est identique, avec cinq en-têtes supplémentaires (`<array>`, `<map>`, `<memory>`, `<string>` et `<vector>`).

| Fichier | Compilation | Exécution |
|---|---:|---:|
| Programme de base | à relever | à relever |
| Avec cinq en-têtes supplémentaires | à relever | à relever |

Sous PowerShell, on peut mesurer les deux compilations et les deux exécutions avec les commandes suivantes, en adaptant les noms des fichiers si besoin :

```powershell
(Measure-Command { clang++ -std=c++17 -Wall -Wextra base.cpp -o base.exe }).TotalMilliseconds
(Measure-Command { .\base.exe }).TotalMilliseconds
(Measure-Command { clang++ -std=c++17 -Wall -Wextra avec_entetes.cpp -o avec_entetes.exe }).TotalMilliseconds
(Measure-Command { .\avec_entetes.exe }).TotalMilliseconds
```

Les en-têtes supplémentaires peuvent allonger la compilation, car le préprocesseur et le compilateur doivent lire et traiter davantage de déclarations. Ils ne changent pas le travail demandé au programme : si ces en-têtes ne servent à rien dans le calcul, la durée d'exécution devrait rester très proche, souvent trop courte pour être distinguée par une mesure simple. Dans un projet réel, on cherche surtout à réduire le temps de compilation, car il est payé à chaque reconstruction et par chaque personne de l'équipe ; le temps d'exécution ne mérite d'être optimisé que s'il est réellement trop élevé pour l'usage prévu.
