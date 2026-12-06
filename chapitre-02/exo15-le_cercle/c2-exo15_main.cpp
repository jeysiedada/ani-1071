#include <iostream>

int main() {
    int rayon;
    std::cout << "Entrez le rayon du cercle : ";
    std::cin >> rayon;

    if (rayon < 0) {
        std::cout << "Le rayon doit être positif ou nul.\n";
        return 1;
    }

    for (int y = rayon; y >= -rayon; --y) {
        for (int x = -rayon; x <= rayon; ++x) {
            if (x * x + y * y <= rayon * rayon) {
                std::cout << "# ";
            } else {
                std::cout << "  ";
            }
        }
        std::cout << '\n';
    }

    return 0;
}
