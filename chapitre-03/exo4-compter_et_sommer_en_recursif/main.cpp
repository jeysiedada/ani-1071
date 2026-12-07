#include <iostream>

int chiffresRecursif(int n) {
    if (n > -10 && n < 10) {
        return 1;
    }
    return 1 + chiffresRecursif(n / 10);
}

int sommeChiffresRecursif(int n) {
    if (n > -10 && n < 10) {
        return n < 0 ? -n : n;
    }
    int dernier = n % 10;
    if (dernier < 0) {
        dernier = -dernier;
    }
    return dernier + sommeChiffresRecursif(n / 10);
}

int main() {
    int n;
    bool aLuUnEntier = false;
    while (std::cin >> n) {
        aLuUnEntier = true;
        std::cout << chiffresRecursif(n) << '\n';
        std::cout << sommeChiffresRecursif(n) << '\n';
    }
    if (!aLuUnEntier) {
        std::cout << "AUCUN\n";
    }
    return 0;
}