#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    bool modifie = false;
    bool fermee = false;
    int demandes = 0;
    int ignores = 0;

    for (int i = 0; i < n; ++i) {
        std::string evenement;
        std::cin >> evenement;

        if (fermee) {
            ++ignores;
            continue;
        }

        if (evenement == "MODIF") {
            modifie = true;
            std::cout << "modifie\n";
        } else if (evenement == "SAUVE") {
            modifie = false;
            std::cout << "enregistre\n";
        } else if (evenement == "FERMETURE") {
            ++demandes;
            if (modifie) {
                std::cout << "fermeture refusee\n";
            } else {
                std::cout << "fermeture acceptee\n";
                fermee = true;
            }
        }
    }

    std::cout << "DEMANDES " << demandes << "\n";
    std::cout << "IGNORES " << ignores << "\n";
    std::cout << "FERMEE " << (fermee ? "oui" : "non") << "\n";

    return 0;
}
