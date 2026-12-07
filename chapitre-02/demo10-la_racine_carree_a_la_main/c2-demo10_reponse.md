# Démo 10 : la racine carrée à la main

## Méthode de Héron

On part de x = n, puis on remplace x par (x + n/x) / 2 jusqu'à ce que x
change de moins de 10^-9 d'un tour à l'autre. On compte les tours.

## Code

```c
#include <stdio.h>

int heron(double n, double *resultat) {
    double x = n;
    int tours = 0;
    double diff;

    do {
        double nouveau = (x + n / x) / 2;
        diff = nouveau - x;
        if (diff < 0) diff = -diff;   // valeur absolue
        x = nouveau;
        tours++;
    } while (diff >= 1e-9);

    *resultat = x;
    return tours;
}

int main(void) {
    double valeurs[3] = {2, 1000, 1e12};

    for (int i = 0; i < 3; i++) {
        double r;
        int t = heron(valeurs[i], &r);
        printf("n = %.0f : racine = %.10f en %d tours\n", valeurs[i], r, t);
    }
    return 0;
}
```

## Sortie

```
n = 2 : racine = 1.4142135624 en 5 tours
n = 1000 : racine = 31.6227766017 en 10 tours
n = 1000000000000 : racine = 1000000.0000000000 en 26 tours
```

## Observations

| n | tours |
|---|-------|
| 2 | 5 |
| 1000 | 10 |
| 10^12 | 26 |

- Le nombre de tours croît très lentement : n est multiplié par 10^9
  entre 1000 et 10^12, mais on ne passe que de 10 à 26 tours.
- Quand x est loin de la racine (grand n, départ x = n), chaque tour
  divise à peu près x par 2 ; ensuite, près de la racine, la méthode
  converge très vite : le nombre de chiffres justes double à chaque tour.
- C'est pour ça que la méthode est si rapide, même sans `sqrt`.