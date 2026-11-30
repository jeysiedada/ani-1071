#include <iostream>

int main() {
    long long largeur, hauteur, octetsParPixel;
    if (!(std::cin >> largeur >> hauteur >> octetsParPixel)) {
        return 0;
    }

    long long nombrePixels;
    std::cin >> nombrePixels;

    long long dedans = 0;
    for (long long i = 0; i < nombrePixels; ++i) {
        long long x, y;
        std::cin >> x >> y;

        if (x < 0 || x >= largeur || y < 0 || y >= hauteur) {
            std::cout << "HORS\n";
        } else {
            const long long decalage = (y * largeur + x) * octetsParPixel;
            std::cout << decalage << '\n';
            ++dedans;
        }
    }

    const long long tailleLigne = largeur * octetsParPixel;
    const long long tailleTotale = tailleLigne * hauteur;

    std::cout << "LIGNE " << tailleLigne << '\n';
    std::cout << "TAILLE " << tailleTotale << '\n';
    std::cout << "DEDANS " << dedans << '\n';
    return 0;
}