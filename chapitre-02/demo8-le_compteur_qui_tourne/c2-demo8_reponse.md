# Démo 8 : le compteur qui tourne

## Code

```c
#include <stdio.h>

int main(void) {
    int h = 23, m = 59, s = 58;

    for (int i = 0; i < 3; i++) {
        printf("%02d:%02d:%02d\n", h, m, s);

        s = s + 1;        // avance d'une seconde
        m = m + s / 60;   // retenue vers les minutes (0 ou 1)
        s = s % 60;
        h = h + m / 60;   // retenue vers les heures (0 ou 1)
        m = m % 60;
        h = h % 24;       // minuit : 24 devient 0
    }
    return 0;
}
```

## Sortie

```
23:59:58
23:59:59
00:00:00
```

## Explication

- `%02d` affiche un entier sur deux chiffres, avec un zéro devant si besoin.
- La division entière `/ 60` donne la retenue : 0 tant que `s` < 60, 1 quand `s` atteint 60.
- Le modulo `% 60` ramène ensuite `s` (puis `m`) à 0 ; `% 24` fait de même pour `h`.
- Au passage de minuit : `s` = 60 → `m` = 60 → `h` = 24, puis les `%` donnent 00:00:00. Aucun `if` n'est utilisé.