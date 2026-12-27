#include <cmath>
#include <cstdio>

struct Vec2
{
    double x;
    double y;
};

// Par copie : p est une copie de la variable de main, on modifie la copie.
void bougerCopie(Vec2 p)
{
    p.x = p.x + 1;
}

// Par reference : p est la variable de main elle-meme, on la modifie vraiment.
void bougerRef(Vec2& p)
{
    p.x = p.x + 1;
}

// Par reference constante : on lit la variable sans copie et sans pouvoir la modifier.
double longueurRef(const Vec2& p)
{
    // p.x = 0;   // ligne refusee par le compilateur (voir copie.txt)
    return std::sqrt(p.x * p.x + p.y * p.y);
}

int main()
{
    Vec2 v = {3, 4};
    printf("Au depart : x = %g, y = %g\n", v.x, v.y);

    bougerCopie(v);
    printf("Apres bougerCopie : x = %g, y = %g\n", v.x, v.y);

    bougerRef(v);
    printf("Apres bougerRef : x = %g, y = %g\n", v.x, v.y);

    double l = longueurRef(v);
    printf("Apres longueurRef : x = %g, y = %g (longueur = %g)\n", v.x, v.y, l);

    return 0;
}