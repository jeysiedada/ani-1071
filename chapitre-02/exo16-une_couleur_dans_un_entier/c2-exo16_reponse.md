# Exercice 16 — Une couleur dans un entier

## Objectif

Une couleur est représentée sur 32 bits au format `0xRRGGBBAA` :

- `RR` : composante rouge ;
- `GG` : composante verte ;
- `BB` : composante bleue ;
- `AA` : transparence (alpha).

## Code C++

```cpp
#include <iostream>
#include <iomanip>

int main() {
    unsigned int c = 0x2A7FCCFF;

    // Extraction des quatre composantes
    unsigned int rouge = (c >> 24) & 0xFF;
    unsigned int vert  = (c >> 16) & 0xFF;
    unsigned int bleu  = (c >> 8)  & 0xFF;
    unsigned int alpha = c & 0xFF;

    std::cout << "Composantes de la couleur :\n";
    std::cout << "Rouge : " << rouge << '\n';
    std::cout << "Vert  : " << vert << '\n';
    std::cout << "Bleu  : " << bleu << '\n';
    std::cout << "Alpha : " << alpha << '\n';

    // Reconstruction de la couleur
    unsigned int couleur_recomposee =
        (rouge << 24) | (vert << 16) | (bleu << 8) | alpha;

    std::cout << "\nCouleur recomposee : 0x"
              << std::uppercase << std::hex << std::setw(8)
              << std::setfill('0') << couleur_recomposee << '\n';

    std::cout << "Couleur identique : "
              << std::boolalpha << (couleur_recomposee == c) << '\n';

    // Assombrissement : chaque composante RGB est divisée par deux.
    // La composante alpha reste inchangée.
    unsigned int rouge_fonce = rouge / 2;
    unsigned int vert_fonce  = vert / 2;
    unsigned int bleu_fonce  = bleu / 2;

    unsigned int couleur_foncee =
        (rouge_fonce << 24) | (vert_fonce << 16)
        | (bleu_fonce << 8) | alpha;

    std::cout << "Couleur assombrie : 0x"
              << std::uppercase << std::hex << std::setw(8)
              << std::setfill('0') << couleur_foncee << '\n';

    return 0;
}
```

## Explication et résultats attendus

La couleur initiale est `0x2A7FCCFF`.

| Composante | Valeur hexadécimale | Valeur décimale |
|---|---:|---:|
| Rouge | `0x2A` | 42 |
| Vert | `0x7F` | 127 |
| Bleu | `0xCC` | 204 |
| Alpha | `0xFF` | 255 |

Les décalages vers la droite (`>>`) placent chaque composante sur les huit bits de droite. L'opérateur `& 0xFF` isole ensuite ces huit bits.

La reconstruction utilise les décalages vers la gauche (`<<`) pour replacer chaque composante, puis le OU binaire (`|`) pour les réunir. Le test `couleur_recomposee == c` doit afficher `true`.

Pour assombrir la couleur, on divise les composantes rouge, verte et bleue par deux, sans modifier alpha :

- Rouge : `42 / 2 = 21` (`0x15`) ;
- Vert : `127 / 2 = 63` (`0x3F`) ;
- Bleu : `204 / 2 = 102` (`0x66`) ;
- Alpha : `255` (`0xFF`), inchangé.

La couleur assombrie obtenue est donc **`0x153F66FF`**.

### Sortie attendue

```text
Composantes de la couleur :
Rouge : 42
Vert  : 127
Bleu  : 204
Alpha : 255

Couleur recomposee : 0x2A7FCCFF
Couleur identique : true
Couleur assombrie : 0x153F66FF