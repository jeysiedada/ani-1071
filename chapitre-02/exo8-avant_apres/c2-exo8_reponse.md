# Exercice 7 — Menu avec `switch`

## Version initiale

```c
#include <stdio.h>

int main(void)
{
    int choix;

    printf("1. Nouvelle partie\n");
    printf("2. Charger\n");
    printf("3. Options\n");
    printf("4. Quitter\n");
    printf("Votre choix : ");

    if (scanf("%d", &choix) != 1) {
        printf("Entrée invalide.\n");
        return 1;
    }

    switch (choix) {
        case 1:
            printf("Nouvelle partie.\n");
            break;
        case 2:
            printf("Chargement.\n");
            break;
        case 3:
            printf("Options.\n");
            break;
        case 4:
            printf("Au revoir.\n");
            break;
        default:
            printf("Choix invalide.\n");
            break;
    }

    return 0;
}
```

## Après avoir retiré un seul `break`

On retire le `break` du `case 1` et on ne change rien d’autre :

```c
        case 1:
            printf("Nouvelle partie.\n");
            /* break retiré */
        case 2:
            printf("Chargement.\n");
            break;
```

Avec l’entrée `1`, le programme affiche maintenant :

```text
Nouvelle partie.
Chargement.
```

Le `switch` continue dans le cas suivant lorsqu’il ne rencontre pas de `break` : c’est la traversée (fall-through). Les entrées `2`, `3` et `4` gardent leur comportement initial, car leurs `break` sont toujours présents. Toute autre entrée affiche `Choix invalide.` via `default`.