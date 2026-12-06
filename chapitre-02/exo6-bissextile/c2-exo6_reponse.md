# Exercice 6 — Année bissextile

```c
#include <stdio.h>

int main(void)
{
    int annee;

    printf("Entrez une année : ");
    if (scanf("%d", &annee) != 1) {
        printf("Entrée invalide.\n");
        return 1;
    }

    if (annee % 400 == 0) {
        printf("%d est une année bissextile.\n", annee);
    } else if (annee % 100 == 0) {
        printf("%d n'est pas une année bissextile.\n", annee);
    } else if (annee % 4 == 0) {
        printf("%d est une année bissextile.\n", annee);
    } else {
        printf("%d n'est pas une année bissextile.\n", annee);
    }

    return 0;
}
```

On vérifie d’abord la divisibilité par 400, puis par 100, puis par 4. Une année divisible par 400 est bissextile ; une année divisible par 100 mais pas par 400 ne l’est pas ; sinon, elle est bissextile si elle est divisible par 4.

Résultats de vérification :

- `1900` : non bissextile.
- `2000` : bissextile.
- `2024` : bissextile.
- `2100` : non bissextile.
