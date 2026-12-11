#include <iostream>

const int TAILLE_MAX = 100001;

void cribler(bool premier[], int n) {
    for (int i = 0; i <= n; i++) {
        premier[i] = (i >= 2);
    }
    for (long long i = 2; i * i <= n; i++) {
        if (!premier[i]) {
            continue;
        }
        for (long long j = i * i; j <= n; j += i) {
            premier[j] = false;
        }
    }
}

int main() {
    static bool premier[TAILLE_MAX];
    int n;
    std::cin >> n;

    if (n < 2) {
        std::cout << "AUCUN\n";
        return 0;
    }

    cribler(premier, n);
    for (int i = 2; i <= n; i++) {
        if (premier[i]) {
            std::cout << i << '\n';
        }
    }
    return 0;
}