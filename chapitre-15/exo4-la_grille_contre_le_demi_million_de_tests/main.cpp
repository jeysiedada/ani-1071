#include <iostream>
#include <map>
#include <utility>

int main() {
    long long largeur = 0;
    long long hauteur = 0;
    long long cote = 0;
    long long n = 0;
    std::cin >> largeur >> hauteur >> cote >> n;

    // La clé (colonne, ligne) donne directement l'ordre d'affichage voulu
    std::map<std::pair<long long, long long>, long long> cases;
    for (long long i = 0; i < n; ++i) {
        long long x = 0;
        long long y = 0;
        std::cin >> x >> y;
        const long long colonne = (cote == 0) ? 0 : x / cote;
        const long long ligne = (cote == 0) ? 0 : y / cote;
        ++cases[{colonne, ligne}];
    }

    long long grille = 0;
    for (const auto& element : cases) {
        const long long k = element.second;
        const long long tests = k * (k - 1) / 2;
        std::cout << "case " << element.first.first << ' ' << element.first.second << ' ' << k
                  << ' ' << tests << '\n';
        grille += tests;
    }

    const long long naif = n * (n - 1) / 2;
    std::cout << "NAIF " << naif << '\n';
    std::cout << "GRILLE " << grille << '\n';
    std::cout << "EPARGNES " << naif - grille << '\n';
    return 0;
}
