# Démo 11 : la boucle qui simule, en entier

## Hypothèses

Chute libre depuis 100 m sans vitesse initiale, g = 9,81 m/s², pas de 1 ms.
Unités entières : position en mm, vitesse en mm/s, temps en ms.

## Code

```c
#include <stdio.h>

int main(void) {
    /* Version int : mm, mm/s, ms */
    int y = 100000, v = 0, t = 0;
    const int g = 9810;   /* mm/s^2 */
    const int dt = 1;     /* ms */

    while (y > 0) {
        v += g * dt / 1000;   /* 9810 * 1 / 1000 = 9 (9,81 tronqué) */
        y -= v * dt / 1000;
        t += dt;
    }
    printf("int    : impact a t = %d ms\n", t);

    /* Version double : m, m/s, s */
    double yd = 100.0, vd = 0.0, td = 0.0;
    const double gd = 9.81, h = 0.001;

    while (yd > 0) {
        vd += gd * h;
        yd -= vd * h;
        td += h;
    }
    printf("double : impact a t = %.3f s\n", td);
    return 0;
}
```

## Sortie

```
int    : impact a t = 4770 ms
double : impact a t = 4.515 s
```

Valeur exacte : racine(2 × 100 / 9,81) = 4,515 s.

## Comparaison

La version `double` est juste (4,515 s). La version `int` tombe trop
lentement (4,770 s, soit 255 ms d'écart, environ 5,6 %). La cause est la
troncature : à chaque pas, 9,81 mm/s devient 9 mm/s, et `v * dt / 1000`
perd aussi jusqu'à 1 mm par pas. Ces petites erreurs s'accumulent sur
4 770 itérations. On peut les réduire en gardant le reste de la division
(ou en prenant des unités plus fines), mais pas les supprimer.

## Pourquoi des générations de consoles ont tout calculé en entier

1. Les premières consoles (NES, Super Nintendo, Mega Drive) n'avaient pas
   d'unité de calcul flottant : un `double` aurait été émulé par logiciel,
   des dizaines de fois plus lent qu'un `int`.
2. L'entier est rapide, prévisible et occupe peu de mémoire, ce qui comptait
   quand on avait quelques kilo-octets de RAM.
3. Pour représenter des fractions, on utilisait le point fixe : un entier
   dont les derniers bits sont « après la virgule » (par exemple 8 bits
   de fraction, valeur réelle = entier / 256).
4. Gain : vitesse, déterminisme total (même résultat sur chaque machine,
   utile pour les replays et le multijoueur) et pas d'erreurs d'arrondi
   flottant imprévisibles.
5. Perte : précision limitée et erreurs de troncature qui s'accumulent
   (comme ci-dessus).
6. Perte aussi : risque de dépassement (overflow) dans les multiplications,
   et plage de valeurs réduite, car il faut choisir à la main l'échelle de
   chaque grandeur.
7. Le code est plus pénible à écrire et à déboguer : chaque produit demande
   un décalage de bits, et on peut se tromper d'échelle.
8. Quand le matériel a gagné un FPU (PlayStation 2, puis les GPU), le
   flottant est devenu aussi rapide et bien plus commode, et l'entier est
   resté pour les cas où l'on veut un résultat exactement reproductible.