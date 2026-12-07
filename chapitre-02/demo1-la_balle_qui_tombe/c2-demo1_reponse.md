# Démonstration 1 — La balle qui tombe

## Programme C++

La balle est lâchée sans vitesse initiale depuis une hauteur de 100 mètres. La gravité est fixée à `-9.81 m/s²`. Le programme exécute la simulation avec trois pas de temps : `0.1`, `0.01` et `1.0` seconde.

```cpp
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void simuler_chute(double dt)
{
    double y = 100.0;
    double v = 0.0;
    const double g = -9.81;
    int tour = 0;

    while (y > 0.0)
    {
        y += v * dt;
        v += g * dt;
        tour++;
    }

    cout << "dt = " << dt << " s : impact apres "
         << tour * dt << " s ("
         << tour << " tours)" << endl;
}

int main()
{
    cout << fixed << setprecision(3);

    simuler_chute(0.1);
    simuler_chute(0.01);
    simuler_chute(1.0);

    cout << "Temps theorique : environ "
         << sqrt(200.0 / 9.81) << " s" << endl;

    return 0;
}
```

## Résultats

Avec la méthode et l'ordre de mise à jour du programme, on obtient :

| Pas de temps `dt` | Temps d'impact simulé |
|---:|---:|
| 0,1 s | 4,6 s |
| 0,01 s | 4,52 s |
| 1,0 s | 6,0 s |

Le temps théorique de chute libre est d'environ **4,515 secondes**. La simulation avec `dt = 0,01` est donc plus proche de cette valeur que celle avec `dt = 1,0`.

## Explication en cinq lignes

Le programme ne calcule la position de la balle qu'à intervalles réguliers de durée `dt`.  
Entre deux calculs, le mouvement réel est approximé, ce qui crée une erreur numérique.  
Avec un grand pas de temps, la balle peut passer sous le sol entre deux étapes et l'impact est détecté en retard.  
Avec un pas plus petit, les calculs sont plus fréquents et le résultat se rapproche de la valeur théorique.  
Il faut donc choisir un pas de temps adapté pour obtenir une simulation précise sans effectuer trop de calculs.

## Conséquence pour un jeu à 30 ou 144 images par seconde

À 30 images par seconde, une image dure environ `1/30 = 0,0333 s`. À 144 images par seconde, elle dure environ `1/144 = 0,00694 s`.

Si la physique utilise directement la durée entre deux images comme pas de calcul, elle peut évoluer différemment selon la fréquence d'affichage. Pour éviter cela, un jeu peut effectuer ses calculs physiques avec un pas de temps fixe, indépendant du nombre d'images affichées.

## Conclusion

Le pas de temps influence la précision de la simulation. Plus il est petit, plus le résultat est généralement précis, mais plus le programme effectue de calculs. Un jeu vidéo doit séparer la simulation physique de l'affichage pour conserver un comportement cohérent à 30 comme à 144 images par seconde.
