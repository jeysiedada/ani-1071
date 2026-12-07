#include <iostream>
#include <utility>
#include <vector>

int main() {
    int nbTours = 0;
    if (!(std::cin >> nbTours)) {
        return 0;
    }

    std::vector<std::pair<long long, long long>> mouvements(nbTours);
    for (int i = 0; i < nbTours; ++i) {
        std::cin >> mouvements[i].first >> mouvements[i].second;
    }

    long long bruit = 0;
    std::cin >> bruit;

    long long posA = 0;
    long long posB = 0;
    int premiereDivergence = 0;
    int toursIdentiques = 0;

    for (int i = 0; i < nbTours; ++i) {
        int tour = i + 1;
        posA += mouvements[i].first;
        posB += mouvements[i].second + bruit;

        bool identique = (posA == posB);
        if (identique) {
            toursIdentiques++;
        } else if (premiereDivergence == 0) {
            premiereDivergence = tour;
        }

        std::cout << tour << " " << posA << " " << posB << " "
                  << (identique ? "ok" : "divergence") << "\n";
    }

    std::cout << "PREMIERE DIVERGENCE " << premiereDivergence << "\n";
    std::cout << "TOURS IDENTIQUES " << toursIdentiques << "\n";
    std::cout << "VERDICT " << (toursIdentiques == nbTours ? "DETERMINISTE" : "ROMPU") << "\n";

    return 0;
}
