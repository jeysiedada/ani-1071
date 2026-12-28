#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>

int main() {
    long long elements = 0;
    long long ligneCache = 0;
    int c = 0;
    std::cin >> elements >> ligneCache >> c;

    std::map<std::string, long long> tailles;
    long long tailleElement = 0;
    for (int i = 0; i < c; ++i) {
        std::string champ;
        long long taille = 0;
        std::cin >> champ >> taille;
        tailles[champ] = taille;
        tailleElement += taille;
    }

    int l = 0;
    std::cin >> l;
    std::string ligne;
    std::getline(std::cin, ligne);  // fin de la ligne contenant L

    long long totalStructure = 0;
    long long totalParallele = 0;
    for (int i = 1; i <= l; ++i) {
        ligne.clear();
        std::getline(std::cin, ligne);
        std::istringstream flux(ligne);

        std::set<std::string> lus;
        long long somme = 0;
        std::string champ;
        while (flux >> champ) {
            if (tailles.count(champ) != 0 && lus.insert(champ).second) {
                somme += tailles[champ];
            }
        }

        const long long utiles = somme * elements;
        const long long structure = elements * tailleElement;
        const long long parallele = utiles;
        const long long rapport = (parallele == 0) ? 0 : structure * 100 / parallele;

        std::cout << i << ' ' << utiles << ' ' << structure << ' ' << parallele << ' '
                  << rapport << '\n';
        totalStructure += structure;
        totalParallele += parallele;
    }

    std::cout << "STRUCTURE " << totalStructure << '\n';
    std::cout << "PARALLELE " << totalParallele << '\n';
    return 0;
}
