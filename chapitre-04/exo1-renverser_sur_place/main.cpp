#include <iostream>

void renverser(int t[], int n) {
    for (int i = 0; i < n / 2; i++) {
        int temporaire = t[i];
        t[i] = t[n - 1 - i];
        t[n - 1 - i] = temporaire;
    }
}

int main() {
    int t[1000];
    int n;
    std::cin >> n;
    for (int i = 0; i < n; i++) {
        std::cin >> t[i];
    }

    if (n <= 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    renverser(t, n);
    for (int i = 0; i < n; i++) {
        std::cout << t[i] << '\n';
    }
    return 0;
}