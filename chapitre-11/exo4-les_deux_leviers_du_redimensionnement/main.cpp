#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Viewport {
    std::string nom;
    long long x;
    long long y;
    long long largeur;
    long long hauteur;
    long long vides;
};

int main() {
    long long fenetreL, fenetreH;
    long long dessinL, dessinH;
    long long nombrePolitiques;

    if (!(std::cin >> fenetreL >> fenetreH >> dessinL >> dessinH >> nombrePolitiques)) {
        return 0;
    }

    std::vector<Viewport> resultats;
    long long totalVides = 0;

    for (long long i = 0; i < nombrePolitiques; ++i) {
        std::string politique;
        std::cin >> politique;

        long long x = 0;
        long long y = 0;
        long long largeur = 0;
        long long hauteur = 0;

        if (politique == "ETIRER") {
            largeur = fenetreL;
            hauteur = fenetreH;
        } else if (politique == "BANDES") {
            const long long echelle = std::min(
                fenetreL * 1000 / dessinL,
                fenetreH * 1000 / dessinH
            );
            largeur = dessinL * echelle / 1000;
            hauteur = dessinH * echelle / 1000;
            x = (fenetreL - largeur) / 2;
            y = (fenetreH - hauteur) / 2;
        } else if (politique == "FIXE") {
            largeur = dessinL;
            hauteur = dessinH;
            x = (fenetreL - largeur) / 2;
            y = (fenetreH - hauteur) / 2;
        }

        const long long vides = std::max(0LL, fenetreL * fenetreH - largeur * hauteur);
        totalVides += vides;
        resultats.push_back({politique, x, y, largeur, hauteur, vides});
    }

    for (const Viewport& viewport : resultats) {
        std::cout << viewport.nom << ' ' << viewport.x << ' ' << viewport.y << ' '
                  << viewport.largeur << ' ' << viewport.hauteur << ' '
                  << viewport.vides << '\n';
    }
    std::cout << "TOTAL VIDES " << totalVides << '\n';

    return 0;
}