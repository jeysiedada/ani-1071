#include <cstdio>

struct Vec2
{
    double x;
    double y;
};

struct Particule
{
    Vec2 position;
    Vec2 vitesse;
    double vie;
};

struct A { char c; int n; };
struct B { char c; double d; char e; };
struct C { double d; char c; char e; };

// Seconde Particule : vie en premier, puis etat, puis position et vitesse.
struct Particule2
{
    double vie;
    char etat;
    Vec2 position;
    Vec2 vitesse;
};

// Autres ordres essayes pour les quatre membres :
// ordre 2 : etat, vie, position, vitesse
struct Particule2_ordre2
{
    char etat;
    double vie;
    Vec2 position;
    Vec2 vitesse;
};

// ordre 3 : vie, position, vitesse, etat (le char a la fin)
struct Particule2_ordre3
{
    double vie;
    Vec2 position;
    Vec2 vitesse;
    char etat;
};

// ordre 4 : position, etat, vitesse, vie (le char au milieu)
struct Particule2_ordre4
{
    Vec2 position;
    char etat;
    Vec2 vitesse;
    double vie;
};

int main()
{
    printf("Vec2 : %zu\n", sizeof(Vec2));
    printf("Particule : %zu\n", sizeof(Particule));
    printf("A : %zu\n", sizeof(A));
    printf("B : %zu\n", sizeof(B));
    printf("C : %zu\n", sizeof(C));
    printf("Particule2 (vie, etat, position, vitesse) : %zu\n", sizeof(Particule2));
    printf("ordre 2 (etat, vie, position, vitesse) : %zu\n", sizeof(Particule2_ordre2));
    printf("ordre 3 (vie, position, vitesse, etat) : %zu\n", sizeof(Particule2_ordre3));
    printf("ordre 4 (position, etat, vitesse, vie) : %zu\n", sizeof(Particule2_ordre4));
    return 0;
}