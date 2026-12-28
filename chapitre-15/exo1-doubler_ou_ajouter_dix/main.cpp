#include <iostream>
#include <string>

int main() {
    long long insertions = 0;
    long long capaciteInitiale = 0;
    int n = 0;
    std::cin >> insertions >> capaciteInitiale >> n;

    long long plusPetit = 0;
    long long plusGrand = 0;

    for (int i = 0; i < n; ++i) {
        std::string regle;
        std::cin >> regle;
        const bool doubler = (regle == "DOUBLE");
        long long pas = 0;
        if (!doubler) {
            std::cin >> pas;
        }

        long long capacite = capaciteInitiale;
        long long taille = 0;
        long long agrandissements = 0;
        long long copies = 0;

        while (taille < insertions) {
            if (taille == capacite) {
                if (!doubler && pas == 0) {
                    break;
                }
                if (doubler) {
                    capacite = (capacite == 0) ? 1 : capacite * 2;
                } else {
                    capacite += pas;
                }
                ++agrandissements;
                copies += taille;
            }
            // On remplit d'un coup jusqu'au prochain agrandissement
            taille = (capacite < insertions) ? capacite : insertions;
        }

        std::cout << regle;
        if (!doubler) {
            std::cout << pas;
        }
        std::cout << ' ' << agrandissements << ' ' << copies << ' ' << capacite << '\n';

        if (i == 0 || copies < plusPetit) {
            plusPetit = copies;
        }
        if (i == 0 || copies > plusGrand) {
            plusGrand = copies;
        }
    }

    const long long rapport = (plusPetit == 0) ? 0 : plusGrand * 100 / plusPetit;
    std::cout << "MOINS DE COPIES " << plusPetit << '\n';
    std::cout << "RAPPORT " << rapport << '\n';
    return 0;
}