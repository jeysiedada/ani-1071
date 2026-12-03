# Démonstration — coût de l'optimisation

## Programme mesuré

```cpp
#include <iostream>

int main() {
    long long somme = 0;
    for (int i = 0; i < 1'000'000; ++i) {
        somme += i;
    }
    std::cout << somme << '\n';
}
```

La sortie attendue est `499999500000` dans les deux versions.

## Mesures à relever

Avec PowerShell, mesurer les deux compilations et tailles :

```powershell
$tempsO0 = Measure-Command { clang++ -std=c++17 -Wall -Wextra -O0 .\additions.cpp -o .\additions_O0.exe }
$tailleO0 = (Get-Item .\additions_O0.exe).Length
$tempsO2 = Measure-Command { clang++ -std=c++17 -Wall -Wextra -O2 .\additions.cpp -o .\additions_O2.exe }
$tailleO2 = (Get-Item .\additions_O2.exe).Length
$tempsO0.TotalMilliseconds
$tailleO0
$tempsO2.TotalMilliseconds
$tailleO2
```

| Compilation | Temps de compilation | Taille de l'exécutable |
|---|---:|---:|
| Sans optimisation (`-O0`) | à relever (ms) | à relever (octets) |
| Avec `-O2` | à relever (ms) | à relever (octets) |

Les valeurs exactes dépendent de la version de Clang, du système, de l'éditeur de liens et de la machine. Aucun compilateur C++ n'est disponible dans l'environnement où ce fichier a été préparé ; je n'ai donc pas inventé les quatre mesures.

## Conclusion

`-O2` demande au compilateur de chercher des optimisations ; il peut réduire la taille du binaire et le temps d'exécution, au prix d'un travail de compilation parfois plus long. Les résultats mesurés peuvent varier et la taille ne diminue pas nécessairement dans tous les cas. L'option ne change ni le code source ni le résultat attendu : les deux exécutables doivent afficher `499999500000`.