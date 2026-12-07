#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Module {
    std::string nom;
    std::string camp;
    std::vector<std::string> inclusions;
};

std::map<std::string, Module> modules;
std::map<std::string, std::string> memoire;

// Rend le premier module interdit atteint depuis "nom", ou "" s'il n'y en a pas.
std::string premierInterdit(const std::string& nom) {
    auto dejaVu = memoire.find(nom);
    if (dejaVu != memoire.end()) {
        return dejaVu->second;
    }
    std::string resultat;
    const Module& module = modules[nom];
    for (const std::string& inclus : module.inclusions) {
        auto cherche = modules.find(inclus);
        if (cherche == modules.end()) {
            continue;
        }
        if (cherche->second.camp != "REGLES") {
            resultat = inclus;
            break;
        }
        resultat = premierInterdit(inclus);
        if (!resultat.empty()) {
            break;
        }
    }
    memoire[nom] = resultat;
    return resultat;
}

int main() {
    int nombreDeModules;
    std::cin >> nombreDeModules;

    std::vector<std::string> ordre;
    for (int i = 0; i < nombreDeModules; i++) {
        Module module;
        int nombreInclusions;
        std::cin >> module.nom >> module.camp >> nombreInclusions;
        for (int j = 0; j < nombreInclusions; j++) {
            std::string inclus;
            std::cin >> inclus;
            module.inclusions.push_back(inclus);
        }
        ordre.push_back(module.nom);
        modules[module.nom] = module;
    }

    int violations = 0;
    for (const std::string& nom : ordre) {
        if (modules[nom].camp != "REGLES") {
            continue;
        }
        std::string cible = premierInterdit(nom);
        if (!cible.empty()) {
            std::cout << "VIOLATION " << nom << " vers " << cible << '\n';
            violations++;
        }
    }

    std::cout << "VIOLATIONS " << violations << '\n';
    std::cout << "VERDICT " << (violations == 0 ? "TENUE" : "ROMPUE") << '\n';
    return 0;
}