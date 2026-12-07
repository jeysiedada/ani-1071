#include <cstdlib>
#include <iostream>

int main() {
    long long largeurMonde = 0;
    long long largeurEcran = 0;
    if (!(std::cin >> largeurMonde >> largeurEcran)) {
        return 0;
    }

    int nbPoints = 0;
    std::cin >> nbPoints;

    int exacts = 0;
    long long ecartMax = 0;

    for (int i = 0; i < nbPoints; ++i) {
        long long monde = 0;
        std::cin >> monde;

        long long pixel = 0;
        long long retour = 0;

        if (largeurEcran != 0 && largeurMonde != 0) {
            pixel = (monde * largeurEcran) / largeurMonde;
            retour = (pixel * largeurMonde) / largeurEcran;
        }

        long long ecart = std::abs(monde - retour);

        if (ecart == 0) {
            exacts++;
        }
        if (ecart > ecartMax) {
            ecartMax = ecart;
        }

        std::cout << pixel << " " << retour << " " << ecart << "\n";
    }

    std::cout << "EXACTS " << exacts << "\n";
    std::cout << "ECART MAX " << ecartMax << "\n";

    return 0;
}
