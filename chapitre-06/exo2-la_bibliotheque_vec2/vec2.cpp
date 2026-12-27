#include <cmath>
#include <cstdio>

// Le type Vec2 : un vecteur a deux composantes.
struct Vec2
{
    double x;
    double y;
};

// pi ecrit a la main (M_PI est refuse avec -std=c++17).
// J'en garde 20 chiffres apres la virgule, bien plus que ce que double peut stocker.
const double PI = 3.14159265358979323846;

// Somme membre a membre.
Vec2 add(Vec2 a, Vec2 b)
{
    return {a.x + b.x, a.y + b.y};
}

// Difference membre a membre.
Vec2 sub(Vec2 a, Vec2 b)
{
    return {a.x - b.x, a.y - b.y};
}

// Multiplie les deux membres par le reel k.
Vec2 scale(Vec2 a, double k)
{
    return {a.x * k, a.y * k};
}

// Produit scalaire.
double dot(Vec2 a, Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

// Longueur = racine carree de dot(a, a).
double length(Vec2 a)
{
    return std::sqrt(dot(a, a));
}

// a divise par sa longueur. Un vecteur de longueur nulle donne {0, 0}
// (on teste avant de diviser, pour ne jamais diviser par zero).
Vec2 normalize(Vec2 a)
{
    double l = length(a);
    if (l == 0.0) {
        return {0.0, 0.0};
    }
    return scale(a, 1.0 / l);
}

// Interpolation : a + (b - a) * t, en composant add, sub et scale.
Vec2 lerp(Vec2 a, Vec2 b, double t)
{
    return add(a, scale(sub(b, a), t));
}

// Vecteur perpendiculaire.
Vec2 perp(Vec2 a)
{
    return {-a.y, a.x};
}

// Rotation d'un angle en radians.
Vec2 rotate(Vec2 a, double angle)
{
    return {a.x * std::cos(angle) - a.y * std::sin(angle),
            a.x * std::sin(angle) + a.y * std::cos(angle)};
}

// Rebond de la vitesse v sur une surface de normale unitaire n.
Vec2 reflect(Vec2 v, Vec2 n)
{
    return sub(v, scale(n, 2.0 * dot(v, n)));
}

// Degres vers radians.
double radians(double degres)
{
    return degres * PI / 180.0;
}

int main()
{
    // ---- Les quatre verifications demandees ----
    printf("Les quatre :\n");

    printf("length({3, 4}) = %g\n", length({3, 4}));
    printf("dot({1, 0}, {0, 1}) = %g\n", dot({1, 0}, {0, 1}));

    Vec2 r = rotate({1, 0}, radians(90));
    printf("rotate({1, 0}, radians(90)) = {%.17g, %.17g}\n", r.x, r.y);

    Vec2 f = reflect({1, -1}, {0, 1});
    printf("reflect({1, -1}, {0, 1}) = {%g, %g}\n", f.x, f.y);

    // ---- Mes essais : au moins un par autre fonction ----
    printf("\nMes essais :\n");

    Vec2 a = add({1, 2}, {3, 4});
    printf("add({1, 2}, {3, 4}) = {%g, %g}\n", a.x, a.y);

    Vec2 s = sub({5, 5}, {2, 3});
    printf("sub({5, 5}, {2, 3}) = {%g, %g}\n", s.x, s.y);

    Vec2 c = scale({1, -2}, 3);
    printf("scale({1, -2}, 3) = {%g, %g}\n", c.x, c.y);

    Vec2 n = normalize({3, 4});
    printf("normalize({3, 4}) = {%g, %g}\n", n.x, n.y);

    Vec2 z = normalize({0, 0});
    printf("normalize({0, 0}) = {%g, %g}\n", z.x, z.y);

    Vec2 l = lerp({0, 0}, {10, 20}, 0.25);
    printf("lerp({0, 0}, {10, 20}, 0.25) = {%g, %g}\n", l.x, l.y);

    Vec2 p = perp({2, 5});
    printf("perp({2, 5}) = {%g, %g}\n", p.x, p.y);

    // ---- Epsilon ----
    printf("\nEpsilon :\n");
    printf("rotate({1, 0}, radians(90)).x = %.17g\n", r.x);
    printf("rotate({1, 0}, radians(90)).y = %.17g\n", r.y);

    return 0;
}