#include <iostream>

int main() {
    std::cout << "Nombres premiers inférieurs à 100 :\n";

    for (int nombre = 2; nombre < 100; ++nombre) {
        bool estPremier = true;

        for (int diviseur = 2; diviseur * diviseur <= nombre; ++diviseur) {
            if (nombre % diviseur == 0) {
                estPremier = false;
                break;
            }
        }

        if (estPremier) {
            std::cout << nombre << ' ';
        }
    }

    std::cout << '\n';
    return 0;
}
