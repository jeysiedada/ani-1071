# Démo 9 : le mouvement brownien

## Idée clé : compter sans tableau

On n'a pas de tableau pour mémoriser les cases visitées. Mais `rand()` est
déterministe : avec la même graine (`srand(graine)`), on obtient exactement
la même marche. Pour savoir si une case (x, y) a été visitée, on **rejoue la
marche depuis le début** et on regarde si le point est passé par cette case.
On fait ça pour chacune des 21 × 21 cases : on compte les cases distinctes
et on dessine la grille en même temps.

## Code

```c
#include <stdio.h>
#include <stdlib.h>

#define N 21
#define TOURS 200
#define GRAINE 42

void avancer(int *x, int *y) {
    switch (rand() % 4) {
        case 0: *y -= 1; break;   // haut
        case 1: *y += 1; break;   // bas
        case 2: *x -= 1; break;   // gauche
        case 3: *x += 1; break;   // droite
    }
    // on reste dans la grille
    if (*x < 0) *x = 0;
    if (*x > N - 1) *x = N - 1;
    if (*y < 0) *y = 0;
    if (*y > N - 1) *y = N - 1;
}

// Rejoue la marche : 1 si la case (cx, cy) a été visitée, sinon 0
int visitee(int cx, int cy) {
    int x = N / 2, y = N / 2;
    srand(GRAINE);
    if (x == cx && y == cy) return 1;
    for (int t = 0; t < TOURS; t++) {
        avancer(&x, &y);
        if (x == cx && y == cy) return 1;
    }
    return 0;
}

int main(void) {
    // position finale
    int fx = N / 2, fy = N / 2;
    srand(GRAINE);
    for (int t = 0; t < TOURS; t++) avancer(&fx, &fy);

    int distinctes = 0;
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            if (x == fx && y == fy) {
                putchar('#');
                distinctes++;          // la case finale est visitée
            } else if (visitee(x, y)) {
                putchar('.');
                distinctes++;
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
    printf("Cases distinctes visitees : %d\n", distinctes);
    return 0;
}
```

## Réponse aux questions

- **Combien de cases distinctes ?** Le programme l'affiche en dernière ligne
  (le nombre dépend de la graine ; il est toujours ≤ 201, car 200 pas + la
  case de départ, et plus petit dès qu'on repasse sur une case).
- **Comment le savoir sans tableau ?** En rejouant la même marche avec
  `srand(GRAINE)` pour chaque case de la grille : si le point y passe,
  elle est visitée. C'est lent (441 × 200 pas), mais sans mémoire.