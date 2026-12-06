#include <iostream>

int main() {
    int nombre;
    std::cout << "Entrez un entier positif ou nul : ";
    std::cin >> nombre;

    int nombreDeChiffres = 0;
    do {
        ++nombreDeChiffres;
        nombre /= 10;
    } while (nombre != 0);

    std::cout << "Nombre de chiffres : " << nombreDeChiffres << '\n';
    return 0;
}