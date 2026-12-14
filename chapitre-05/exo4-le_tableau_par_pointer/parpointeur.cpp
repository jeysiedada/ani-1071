#include <cstdio>
#include <cstring>

int somme(const int* t, int n) {
    int total = 0;
    const int* fin = t + n;
    for (const int* p = t; p < fin; ++p) {
        total += *p;
    }
    return total;
}

int maximum(const int* t, int n) {
    int maxVal = *t;
    const int* fin = t + n;
    for (const int* p = t + 1; p < fin; ++p) {
        if (*p > maxVal) {
            maxVal = *p;
        }
    }
    return maxVal;
}

void inverser(int* t, int n) {
    int* gauche = t;
    int* droite = t + n - 1;
    while (gauche < droite) {
        int temp = *gauche;
        *gauche = *droite;
        *droite = temp;
        ++gauche;
        --droite;
    }
}

int longueur(const char* s) {
    const char* p = s;
    while (*p != '\0') {
        ++p;
    }
    return static_cast<int>(p - s);
}

int main() {
    const int t1[] = {12, 7, 19, 3, 15};
    printf("somme({12, 7, 19, 3, 15}, 5) = %d\n", somme(t1, 5));
    printf("maximum({12, 7, 19, 3, 15}, 5) = %d\n", maximum(t1, 5));

    int t2[] = {1, 2, 3, 4, 5};
    inverser(t2, 5);
    printf("inverser({1, 2, 3, 4, 5}, 5) -> %d, %d, %d, %d, %d\n",
           *(t2 + 0), *(t2 + 1), *(t2 + 2), *(t2 + 3), *(t2 + 4));

    const char* s1 = "bonjour";
    printf("longueur(\"bonjour\") = %d | strlen(\"bonjour\") = %zu\n",
           longueur(s1), strlen(s1));

    const char* s2 = "Yaound\xc3\xa9";
    printf("longueur(\"Yaound\xc3\xa9\") = %d | strlen(\"Yaound\xc3\xa9\") = %zu\n",
           longueur(s2), strlen(s2));

    return 0;
}