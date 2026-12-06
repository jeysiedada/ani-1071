#include <iostream>

int main() {
    long long n;
    std::cout << "Entrez un entier n > 1 : ";
    std::cin >> n;

    if (n <= 1) {
        std::cout << "L'entier doit être supérieur à 1.\n";
        return 1;
    }

    int etapes = 0;
    std::cout << "Suite : " << n;

    while (n != 1) {
        if (n % 2 == 0) {
            n /= 2;
        } else {
            n = 3 * n + 1;
        }
        ++etapes;
        std::cout << " -> " << n;
    }

    std::cout << "\nNombre d'étapes : " << etapes << '\n';
    return 0;
}