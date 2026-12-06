 Exercice 4 — Table de multiplication

```c
#include <stdio.h>

int main(void)
{
    for (int ligne = 1; ligne <= 10; ligne++) {
        for (int colonne = 1; colonne <= 10; colonne++) {
            printf("%4d", ligne * colonne);
        }
        printf("\n");
    }

    return 0;
}
```

Dans `printf`, `%4d` affiche un entier dans un champ d’au moins quatre caractères. Si le nombre occupe moins de quatre caractères, des espaces sont ajoutés à gauche : les colonnes s’alignent à droite. Le produit maximal est `10 × 10 = 100`, donc la largeur de quatre caractères laisse une espace entre les colonnes.
