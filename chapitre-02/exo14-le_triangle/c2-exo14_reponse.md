# Exercice 14 — Le triangle

```cpp
#include <iostream>

int main() {
    int hauteur;
    std::cout << "Entrez la hauteur du triangle : ";
    std::cin >> hauteur;

    for (int ligne = 1; ligne <= hauteur; ++ligne) {
        for (int espace = 0; espace < hauteur - ligne; ++espace) {
            std::cout << ' ';
        }

        for (int etoile = 0; etoile < 2 * ligne - 1; ++etoile) {
            std::cout << '*';
        }

        std::cout << '\n';
    }

    return 0;
}
```

Pour une hauteur `h`, la ligne `k` commence par `h - k` espaces, puis contient `2k - 1` étoiles. Aucun espace n’est ajouté après les étoiles. Par exemple, pour `h = 4`, le programme affiche :

```text
   *
  ***
 *****
*******
```