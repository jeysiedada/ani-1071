#include <cstdio>

void deplier(int i, int largeur, int& x, int& y) {
    y = i / largeur;
    x = i % largeur;
}

void minMax(const int t[], int n, int& min, int& max) {
    min = t[0];
    max = t[0];
    for (int i = 1; i < n; ++i) {
        if (t[i] < min) {
            min = t[i];
        }
        if (t[i] > max) {
            max = t[i];
        }
    }
}

bool diviser(int a, int b, int& quotient, int& reste) {
    if (b == 0) {
        return false;
    }
    quotient = a / b;
    reste = a % b;
    return true;
}

int main() {
    int x = 0, y = 0;

    deplier(0, 40, x, y);
    printf("[deplier] i=0, largeur=40 -> x=%d, y=%d\n", x, y);

    deplier(39, 40, x, y);
    printf("[deplier] i=39, largeur=40 -> x=%d, y=%d\n", x, y);

    deplier(85, 40, x, y);
    printf("[deplier] i=85, largeur=40 -> x=%d, y=%d\n", x, y);

    const int tab[] = {12, 7, 19, 3, 15};
    int minVal = 0, maxVal = 0;
    minMax(tab, 5, minVal, maxVal);
    printf("[minMax] t={12, 7, 19, 3, 15}, n=5 -> min=%d, max=%d\n", minVal, maxVal);

    int q = -999, r = -999;
    bool ok1 = diviser(17, 5, q, r);
    printf("[diviser] a=17, b=5 -> retour=%d, quotient=%d, reste=%d\n", ok1 ? 1 : 0, q, r);

    bool ok2 = diviser(42, 6, q, r);
    printf("[diviser] a=42, b=6 -> retour=%d, quotient=%d, reste=%d\n", ok2 ? 1 : 0, q, r);

    q = -999;
    r = -888;
    printf("[diviser par 0 avant] quotient=%d, reste=%d\n", q, r);
    bool okZero = diviser(10, 0, q, r);
    printf("[diviser par 0 apres] retour=%s, quotient=%d, reste=%d\n", okZero ? "true" : "false", q, r);

    return 0;
}