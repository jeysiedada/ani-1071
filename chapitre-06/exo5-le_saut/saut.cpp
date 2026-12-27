#include <cmath>
#include <cstdio>

struct Vec2
{
    double x;
    double y;
};

// Euler semi-implicite : on met la vitesse a jour d'abord, puis la position.
void eulerSemiImplicite(Vec2& p, Vec2& v, Vec2 a, double dt)
{
    v.x = v.x + a.x * dt;
    v.y = v.y + a.y * dt;
    p.x = p.x + v.x * dt;
    p.y = p.y + v.y * dt;
}

// Simule un saut avec le pas dt et rend la plus grande hauteur atteinte.
double hauteurMax(double v0, double dt)
{
    Vec2 p = {0, 0};
    Vec2 v = {0, v0};
    Vec2 a = {0, -9.81};

    double maxi = 0;
    // on avance pas a pas jusqu'a ce que le personnage retombe au sol
    do {
        eulerSemiImplicite(p, v, a, dt);
        if (p.y > maxi) {
            maxi = p.y;
        }
    } while (p.y > 0);

    return maxi;
}

int main()
{
    double h = 3.0;
    double g = 9.81;

    // Formule : v0 = racine de 2 * g * h
    double v0 = std::sqrt(2 * g * h);
    printf("v0 = %.6f\n", v0);

    // 1.0 / 120 et non 1 / 120 (division entiere = 0)
    double pas120 = 1.0 / 120;
    double pas30 = 1.0 / 30;
    double pasPetit = 1.0 / 1000;

    printf("1/120 : hauteur max = %.6f\n", hauteurMax(v0, pas120));
    printf("1/30 : hauteur max = %.6f\n", hauteurMax(v0, pas30));
    printf("1/1000 : hauteur max = %.6f\n", hauteurMax(v0, pasPetit));
    printf("1/10000 : hauteur max = %.6f\n", hauteurMax(v0, 1.0 / 10000));

    return 0;
}