# Exercice 18 — PGCD sans division

## 1. PGCD par soustractions successives

Le principe consiste à remplacer le plus grand des deux entiers par la différence entre les deux, jusqu'à ce que les deux valeurs soient égales.

```cpp
int pgcd_soustraction(int a, int b, int& tours)
{
    tours = 0;

    while (a != b)
    {
        if (a > b)
            a = a - b;
        else
            b = b - a;

        tours++;
    }

    return a;
}
```

À chaque passage dans la boucle, on effectue une soustraction et on incrémente le compteur `tours`. Lorsque `a` et `b` deviennent égaux, leur valeur commune est le PGCD.

## 2. Version avec l'algorithme d'Euclide

L'algorithme d'Euclide utilise le reste de la division. Tant que `b` est différent de zéro, on calcule le reste `x = a % b`, puis on remplace `a` par `b` et `b` par `x`.

```cpp
int pgcd_euclide(int a, int b, int& tours)
{
    tours = 0;

    while (b != 0)
    {
        int x = a % b;
        a = b;
        b = x;
        tours++;
    }

    return a;
}
```

Lorsque `b` vaut zéro, `a` contient le PGCD.

## 3. Résultats et nombre de tours

Un tour correspond à une exécution complète du corps de la boucle.

| Couple | Méthode | PGCD | Nombre de tours |
|---|---|---:|---:|
| (107, 462) | Soustractions successives | 1 | 17 |
| (107, 462) | Algorithme d'Euclide | 1 | 6 |
| (1 000 000, 1) | Soustractions successives | 1 | 999 999 |
| (1 000 000, 1) | Algorithme d'Euclide | 1 | 1 |

## 4. Conclusion

Les deux méthodes donnent le même résultat : le PGCD des deux entiers.

Cependant, elles n'ont pas la même efficacité. Pour le couple (1 000 000, 1), la méthode par soustractions effectue 999 999 tours, alors que l'algorithme d'Euclide n'en effectue qu'un seul.

L'algorithme d'Euclide est donc beaucoup plus rapide, surtout lorsque les nombres sont très différents. Il réduit le problème en utilisant les restes successifs plutôt qu'en répétant de nombreuses soustractions.
