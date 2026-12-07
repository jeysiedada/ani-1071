#include "partie.h"

Partie creerPartie(long long largeurMonde, long long hauteurBriques,
                   const std::vector<long long>& briques,
                   long long balleX, long long balleY,
                   long long balleVx, long long balleVy) {
    Partie p{};
    p.largeurMonde = largeurMonde;
    p.hauteurBriques = hauteurBriques;
    p.briques = briques;
    p.balleX = balleX;
    p.balleY = balleY;
    p.balleVx = balleVx;
    p.balleVy = balleVy;
    p.score = 0;
    p.rebonds = 0;
    return p;
}

void avancerTour(Partie& partie) {
    partie.balleX += partie.balleVx;
    partie.balleY += partie.balleVy;

    if (partie.balleX < 0 || partie.balleX > partie.largeurMonde) {
        partie.balleVx = -partie.balleVx;
        partie.rebonds++;
    }

    if (partie.balleY == partie.hauteurBriques) {
        for (int i = 0; i < static_cast<int>(partie.briques.size()); ++i) {
            if (partie.briques[i] == partie.balleX) {
                partie.briques.erase(partie.briques.begin() + i);
                partie.score += 10;
                partie.balleVy = -partie.balleVy;
                break;
            }
        }
    }
}
