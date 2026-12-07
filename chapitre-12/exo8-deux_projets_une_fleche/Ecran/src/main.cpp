#include <NKCanvas/NKCanvas.h>
#include "partie.h"

namespace {

int mondeVersPixel(long long valeurMonde, long long tailleMonde, int tailleEcran) {
    if (tailleMonde == 0 || tailleEcran == 0) {
        return 0;
    }
    return static_cast<int>((valeurMonde * tailleEcran) / tailleMonde);
}

} // namespace

int main() {
    const int largeurEcran = 800;
    const int hauteurEcran = 600;
    const long long largeurMonde = 1000;
    const long long hauteurMonde = 1000;

    Partie partie = creerPartie(largeurMonde, 200, {200, 400, 600, 800}, 500, 700, 8, -10);

    NKWindow window("Casse-briques", largeurEcran, hauteurEcran);
    while (window.isOpen()) {
        avancerTour(partie);

        window.clear(NKColor::Black);

        int briqueLargeurPx = mondeVersPixel(80, largeurMonde, largeurEcran);
        int briqueHauteurPx = mondeVersPixel(30, hauteurMonde, hauteurEcran);
        int briqueYPx = mondeVersPixel(partie.hauteurBriques, hauteurMonde, hauteurEcran);

        for (long long briqueX : partie.briques) {
            int briqueXPx = mondeVersPixel(briqueX, largeurMonde, largeurEcran);
            window.drawRect(briqueXPx - briqueLargeurPx / 2, briqueYPx,
                            briqueLargeurPx, briqueHauteurPx, NKColor::Cyan);
        }

        int balleXPx = mondeVersPixel(partie.balleX, largeurMonde, largeurEcran);
        int balleYPx = mondeVersPixel(partie.balleY, hauteurMonde, hauteurEcran);
        int rayonPx = mondeVersPixel(15, largeurMonde, largeurEcran);

        window.drawCircle(balleXPx, balleYPx, rayonPx, NKColor::White);
        window.display();
    }

    return 0;
}
