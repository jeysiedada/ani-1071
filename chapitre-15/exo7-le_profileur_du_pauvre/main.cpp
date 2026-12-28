#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Bloc {
    std::string nom;
    long long appels;
    long long total;
};

int main() {
    long long n = 0;
    std::cin >> n;

    std::vector<Bloc> blocs;  // dans l'ordre de première rencontre
    std::map<std::string, std::size_t> indices;
    long long totalGeneral = 0;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long duree = 0;
        std::cin >> nom >> duree;
        if (indices.count(nom) == 0) {
            indices[nom] = blocs.size();
            blocs.push_back({nom, 0, 0});
        }
        Bloc& bloc = blocs[indices[nom]];
        ++bloc.appels;
        bloc.total += duree;
        totalGeneral += duree;
    }

    // Tri stable : à égalité, le premier rencontré reste devant
    std::stable_sort(blocs.begin(), blocs.end(),
                     [](const Bloc& a, const Bloc& b) { return a.total > b.total; });

    long long totalTete = 0;
    for (std::size_t i = 0; i < blocs.size() && i < 5; ++i) {
        const Bloc& bloc = blocs[i];
        const long long part = (totalGeneral == 0) ? 0 : bloc.total * 100 / totalGeneral;
        std::cout << bloc.nom << ' ' << bloc.appels << ' ' << bloc.total << ' '
                  << bloc.total / bloc.appels << ' ' << part << '\n';
        totalTete += bloc.total;
    }

    const long long tete = (totalGeneral == 0) ? 0 : totalTete * 100 / totalGeneral;
    std::cout << "TOTAL " << totalGeneral << '\n';
    std::cout << "TETE " << tete << '\n';
    return 0;
}
