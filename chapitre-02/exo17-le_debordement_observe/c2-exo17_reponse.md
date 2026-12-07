# Exercice 17 — Le débordement observé

## Objectif

Observer le doublement successif d'un entier et comprendre ce qui se passe lorsque sa valeur dépasse la capacité de son type.

## Programme

Le fichier `c2-exo17_main.cpp` effectue les observations demandées pour `int`, `long long` et `unsigned int`, puis recommence en utilisant `x <<= 1` au lieu de `x *= 2`.

Pour que les calculs soient définis par la norme C++, le programme utilise le type non signé de même largeur pour suivre les motifs binaires. Cela permet d'observer le débordement sans dépendre d'un débordement signé indéfini.

## Résultats sur une machine courante

En supposant `int` et `unsigned int` sur 32 bits et `long long` sur 64 bits :

| Type | Largeur | Tour où le bit de poids fort est atteint |
|---|---:|---:|
| `int` | 32 bits | 32 |
| `long long` | 64 bits | 64 |
| `unsigned int` | 32 bits | 32 |

Pour `unsigned int`, en partant de 1, la valeur devient zéro au tour 33 : le calcul est effectué modulo \(2^{32}\).

## Explication binaire

Chaque doublement déplace le bit `1` d'une position vers la gauche :

```text
000...0001
000...0010
000...0100
000...1000
...
100...0000
000...0000
```

Pour un entier non signé de N bits, les calculs sont effectués modulo \(2^N\). Le bit qui dépasse la largeur est perdu. C'est pourquoi la valeur devient zéro après le cycle.

Sur une machine utilisant la représentation en complément à deux, le motif `100...0000` correspond à la plus petite valeur négative représentable pour un entier signé. Le bit de poids fort est donc le bit de signe.

## Attention au débordement signé en C++

En C++, le débordement d'un entier signé (`int` ou `long long`) avec `x *= 2` a un **comportement indéfini**. Le langage ne garantit donc pas l'affichage d'une valeur négative puis de zéro. Le résultat peut dépendre du compilateur et des optimisations.

Le même problème existe avec `x <<= 1` si le résultat n'est pas représentable dans le type signé. Remplacer la multiplication par un décalage à gauche ne rend pas le débordement signé valide.

En revanche, le débordement d'un entier non signé est défini : le résultat est réduit modulo \(2^N\).

## Conclusion

`x *= 2` et `x <<= 1` font évoluer les bits de la même manière tant que les opérations restent valides. Pour observer un débordement de façon portable en C++, il faut utiliser un type non signé. Les nombres de bits et les tours indiqués ci-dessus correspondent aux largeurs habituelles de 32 et 64 bits.
