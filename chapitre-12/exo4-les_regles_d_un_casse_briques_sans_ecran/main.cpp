#include <iostream>
#include <vector>

int main() {
    int largeur = 0;
    int hauteurBriques = 0;
    if (!(std::cin >> largeur >> hauteurBriques)) {
        return 0;
    }

    int nbBriques = 0;
    std::cin >> nbBriques;

    std::vector<int> briques(nbBriques);
    for (int i = 0; i < nbBriques; ++i) {
        std::cin >> briques[i];
    }

    int x = 0;
    int y = 0;
    int vx = 0;
    int vy = 0;
    int nbTours = 0;
    std::cin >> x >> y >> vx >> vy >> nbTours;

    int score = 0;
    int rebonds = 0;
    int briquesRestantes = nbBriques;

    for (int tour = 1; tour <= nbTours; ++tour) {
        // 1. La balle avance
        x += vx;
        y += vy;

        // 2. Test des bords gauche/droite (un seul test pour ne compter qu'un rebond)
        if (x < 0 || x > largeur) {
            vx = -vx;
            rebonds++;
        }

        // 3. Test de collision avec une brique à la hauteur exacte
        if (y == hauteurBriques) {
            bool briqueTouchee = false;
            for (int i = 0; i < static_cast<int>(briques.size()); ++i) {
                if (briques[i] == x) {
                    briques.erase(briques.begin() + i);
                    briquesRestantes--;
                    score += 10;
                    briqueTouchee = true;
                    break;
                }
            }
            if (briqueTouchee) {
                vy = -vy;
            }
        }

        std::cout << tour << " " << x << " " << y << " " << score << "\n";
    }

    std::cout << "BRIQUES " << briquesRestantes << "\n";
    std::cout << "REBONDS " << rebonds << "\n";
    std::cout << "SCORE " << score << "\n";

    return 0;
}
