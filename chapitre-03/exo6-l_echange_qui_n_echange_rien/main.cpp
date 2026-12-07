#include <iostream>

void echangerParValeur(int a, int b) {
    int temporaire = a;
    a = b;
    b = temporaire;
}

void echangerParReference(int& a, int& b) {
    int temporaire = a;
    a = b;
    b = temporaire;
}

int main() {
    int a, b;
    std::cin >> a >> b;

    echangerParValeur(a, b);
    std::cout << a << '\n';
    std::cout << b << '\n';

    echangerParReference(a, b);
    std::cout << a << '\n';
    std::cout << b << '\n';
    return 0;
}