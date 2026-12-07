#include <iostream>
#include <vector>

long long nombreDeTours(long long largeur, long long depart, long long vitesse) {
    long long reste = largeur - depart;
    if (vitesse <= 0 || reste <= 0) {
        return 0;
    }
    return (reste + vitesse - 1) / vitesse;
}

int main() {
    long long departPixels, vitessePixels;
    long long largeurMonde, departMonde, vitesseMonde;
    int nombreFenetres;
    std::cin >> departPixels >> vitessePixels;
    std::cin >> largeurMonde >> departMonde >> vitesseMonde;
    std::cin >> nombreFenetres;

    std::vector<long long> toursPixels;
    std::vector<long long> toursMonde;
    for (int i = 0; i < nombreFenetres; i++) {
        long long largeurFenetre;
        std::cin >> largeurFenetre;
        toursPixels.push_back(nombreDeTours(largeurFenetre, departPixels, vitessePixels));
        toursMonde.push_back(nombreDeTours(largeurMonde, departMonde, vitesseMonde));
    }

    bool pixelsConstant = true;
    bool mondeConstant = true;
    for (std::size_t i = 0; i < toursPixels.size(); i++) {
        std::cout << toursPixels[i] << ' ' << toursMonde[i] << '\n';
        if (toursPixels[i] != toursPixels[0]) {
            pixelsConstant = false;
        }
        if (toursMonde[i] != toursMonde[0]) {
            mondeConstant = false;
        }
    }

    std::cout << "PIXELS CONSTANT " << (pixelsConstant ? "oui" : "non") << '\n';
    std::cout << "MONDE CONSTANT " << (mondeConstant ? "oui" : "non") << '\n';
    return 0;
}