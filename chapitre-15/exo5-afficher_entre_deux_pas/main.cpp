#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    long long pasSimulation = 0;
    long long pasAffichage = 0;
    long long n = 0;
    std::cin >> pasSimulation >> pasAffichage >> n;

    std::vector<long long> positions;
    for (long long i = 0; i < n; ++i) {
        long long position = 0;
        std::cin >> position;
        positions.push_back(position);
    }

    long long images = 0;
    long long saut = 0;
    if (n >= 2) {
        const long long fin = (n - 1) * pasSimulation;
        // pasAffichage nul : on évite une boucle sans fin
        if (pasSimulation > 0 && pasAffichage > 0) {
            for (long long instant = 0; instant < fin; instant += pasAffichage) {
                const long long pas = instant / pasSimulation;
                const long long fraction = (instant % pasSimulation) * 1000 / pasSimulation;
                const long long depart = positions[pas];
                const long long arrivee = positions[pas + 1];
                const long long affichee = depart + (arrivee - depart) * fraction / 1000;
                std::cout << images << ' ' << instant << ' ' << fraction << ' ' << affichee
                          << '\n';
                ++images;
            }
        }
        for (long long i = 1; i < n; ++i) {
            saut = std::max(saut, std::llabs(positions[i] - positions[i - 1]));
        }
    }

    std::cout << "IMAGES " << images << '\n';
    std::cout << "SANS INTERPOLATION " << saut << '\n';
    return 0;
}
