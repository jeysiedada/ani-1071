# Démonstration — un programme qui échoue exprès

Le programme lit un entier et renvoie `0` s'il est pair, `1` s'il est impair. Il n'affiche rien : le résultat est transmis par le code de sortie.

```cpp
#include <iostream>

int main() {
    long long nombre;
    if (!(std::cin >> nombre)) {
        return 2;
    }
    return (nombre % 2 == 0) ? 0 : 1;
}
```

Compilation : `clang++ -std=c++17 -Wall -Wextra programme.cpp -o programme`.

Dans PowerShell, lancer chaque essai séparément et lire le code retourné :

```powershell
"4" | .\programme.exe
$LASTEXITCODE
"7" | .\programme.exe
$LASTEXITCODE
"0" | .\programme.exe
$LASTEXITCODE
"-3" | .\programme.exe
$LASTEXITCODE
```

| Entrée | Propriété | Code de sortie attendu |
|---:|---|---:|
| 4 | paire | 0 |
| 7 | impaire | 1 |
| 0 | paire | 0 |
| -3 | impair | 1 |

Le code de sortie est une valeur destinée au système ou au programme appelant ; il n'est pas affiché automatiquement dans la console.