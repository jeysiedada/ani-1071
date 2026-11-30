#include <iostream>

int main() {
    long long viewportX, viewportY, viewportLargeur, viewportHauteur;
    long long centreX, centreY, vueLargeur, vueHauteur;
    long long nombrePoints;

    if (!(std::cin >> viewportX >> viewportY >> viewportLargeur >> viewportHauteur
                  >> centreX >> centreY >> vueLargeur >> vueHauteur
                  >> nombrePoints)) {
        return 0;
    }

    long long visibles = 0;
    long long ecartees = 0;

    const long long gauche = centreX - vueLargeur / 2;
    const long long haut = centreY - vueHauteur / 2;
    const long long droite = gauche + vueLargeur;
    const long long bas = haut + vueHauteur;

    for (long long i = 0; i < nombrePoints; ++i) {
        long long mondeX, mondeY;
        std::cin >> mondeX >> mondeY;

        if (vueLargeur <= 0 || vueHauteur <= 0
            || mondeX < gauche || mondeX > droite
            || mondeY < haut || mondeY > bas) {
            std::cout << "HORS VUE\n";
            ++ecartees;
        } else {
            const long long ecranX = viewportX
                + (mondeX - gauche) * viewportLargeur / vueLargeur;
            const long long ecranY = viewportY
                + (mondeY - haut) * viewportHauteur / vueHauteur;
            std::cout << ecranX << ' ' << ecranY << '\n';
            ++visibles;
        }
    }

    std::cout << "VISIBLES " << visibles << '\n';
    std::cout << "ECARTEES " << ecartees << '\n';
    return 0;
}