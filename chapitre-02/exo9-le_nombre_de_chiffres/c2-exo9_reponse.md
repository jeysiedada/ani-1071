# Exercice 9 — Le nombre de chiffres

Le programme lit un entier positif ou nul, puis compte ses chiffres sans le convertir en texte. Il divise le nombre par 10 à chaque passage dans la boucle et incrémente le compteur.

La boucle `do...while` garantit qu’au moins un chiffre est compté : pour `0`, le résultat est donc `1`.

## Vérifications

| Entrée | Nombre de chiffres |
| ---: | ---: |
| 7 | 1 |
| 42 | 2 |
| 1000 | 4 |
| 2147483647 | 10 |
| 0 | 1 |

Le programme suppose une entrée entière valide et non négative, conformément à l’énoncé.
