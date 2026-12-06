# Exercice 13 — Trois ternaires

```cpp
#include <iostream>

int main() {
    int premier, deuxieme;
    std::cout << "Entrez deux entiers : ";
    std::cin >> premier >> deuxieme;

    std::cout << "Le plus petit : "
              << (premier < deuxieme ? premier : deuxieme) << '\n';
    std::cout << "Le plus grand : "
              << (premier > deuxieme ? premier : deuxieme) << '\n';
    std::cout << premier << " est "
              << (premier % 2 == 0 ? "pair" : "impair") << '\n';
    std::cout << premier << ' '
              << (premier == 1 ? "objet" : "objets") << '\n';

    return 0;
}
```

Les deux entiers sont lus une seule fois. Les deux premiers ternaires choisissent le minimum et le maximum, le troisième détermine la parité du premier entier, et le dernier choisit le singulier ou le pluriel selon sa valeur. Les quatre résultats sont affichés sur des lignes distinctes, sans utiliser `if`.
