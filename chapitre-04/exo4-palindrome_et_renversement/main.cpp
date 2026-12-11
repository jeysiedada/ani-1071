#include <cstdio>

int longueur(const char s[]) {
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

bool estPalindrome(const char s[]) {
    int n = longueur(s);
    for (int i = 0; i < n / 2; i++) {
        if (s[i] != s[n - 1 - i]) {
            return false;
        }
    }
    return true;
}

void renverserTexte(char s[]) {
    int n = longueur(s);
    for (int i = 0; i < n / 2; i++) {
        char temporaire = s[i];
        s[i] = s[n - 1 - i];
        s[n - 1 - i] = temporaire;
    }
}

int main() {
    char s[201];
    s[0] = '\0';
    if (std::scanf("%200s", s) != 1) {
        s[0] = '\0';
    }

    std::printf("%s\n", estPalindrome(s) ? "oui" : "non");
    renverserTexte(s);
    std::printf("%s\n", s);
    return 0;
}