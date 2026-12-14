#include <cstdio>

int main() {
    int x = 1, y = 2;
    const int* a = &x;
    int* const b = &x;
    const int* const c = &x;

    // Essais sur a (const int*) :
    // *a = 5;    // refusé : écriture interdite à travers un pointeur vers int constant
    a = &y;       // acceptée : le pointeur a lui-même n'est pas const

    // Essais sur b (int* const) :
    *b = 5;       // acceptée : la valeur pointée (x) n'est pas const
    // b = &y;    // refusé : le pointeur b lui-même est const

    // Essais sur c (const int* const) :
    // *c = 5;    // refusé : la valeur pointée est const
    // c = &y;    // refusé : le pointeur c lui-même est const

    printf("x=%d, y=%d, *a=%d, *b=%d, *c=%d\n", x, y, *a, *b, *c);
    return 0;
}