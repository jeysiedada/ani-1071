#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int totalAvancent = 0;
    int totalDessines = 0;
    int totalSurlignes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        int visible = 0;
        int actif = 0;
        int selectionne = 0;

        std::cin >> nom >> visible >> actif >> selectionne;

        std::string etatJeu = (actif == 1) ? "AVANCE" : "FIGE";
        if (actif == 1) {
            totalAvancent++;
        }

        std::string etatEcran = (visible == 1) ? "DESSINE" : "IGNORE";
        if (visible == 1) {
            totalDessines++;
        }

        std::string etatSurlignage = (selectionne == 1 && visible == 1) ? "SURLIGNE" : "-";
        if (selectionne == 1 && visible == 1) {
            totalSurlignes++;
        }

        std::cout << nom << " " << etatJeu << " " << etatEcran << " " << etatSurlignage << "\n";
    }

    std::cout << "AVANCENT " << totalAvancent << "\n";
    std::cout << "DESSINES " << totalDessines << "\n";
    std::cout << "SURLIGNES " << totalSurlignes << "\n";

    return 0;
}
