#include <iostream>

int nombreDeChiffres(int n) {
    if (n == 0) {
        return 1;
    }
    long long v = n;
    if (v < 0) {
        v = -v;
    }
    int compte = 0;
    while (v > 0) {
        v /= 10;
        compte++;
    }
    return compte;
}

int main() {
    int n;
    bool aLuUnEntier = false;
    while (std::cin >> n) {
        aLuUnEntier = true;
        std::cout << nombreDeChiffres(n) << '\n';
    }
    if (!aLuUnEntier) {
        std::cout << "AUCUN\n";
    }
    return 0;
}