#include <iostream>
#include <string>
#include <vector>

struct Fichier {
    std::string nom;
    bool a_une_garde;
    std::vector<std::string> inclus;
};

int trouver_index(const std::vector<Fichier>& fichiers, const std::string& nom) {
    for (std::size_t i = 0; i < fichiers.size(); ++i) {
        if (fichiers[i].nom == nom) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void parcourir_sans_garde(int idx, const std::vector<Fichier>& fichiers, std::vector<int>& compte) {
    for (const std::string& nom_inclus : fichiers[idx].inclus) {
        int cible = trouver_index(fichiers, nom_inclus);
        if (cible != -1) {
            compte[cible]++;
            parcourir_sans_garde(cible, fichiers, compte);
        }
    }
}

void parcourir_avec_garde(int idx, const std::vector<Fichier>& fichiers, std::vector<int>& compte, std::vector<bool>& deja_inclus) {
    for (const std::string& nom_inclus : fichiers[idx].inclus) {
        int cible = trouver_index(fichiers, nom_inclus);
        if (cible != -1) {
            if (fichiers[cible].a_une_garde) {
                if (!deja_inclus[cible]) {
                    deja_inclus[cible] = true;
                    compte[cible]++;
                    parcourir_avec_garde(cible, fichiers, compte, deja_inclus);
                }
            } else {
                compte[cible]++;
                parcourir_avec_garde(cible, fichiers, compte, deja_inclus);
            }
        }
    }
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Fichier> fichiers(n);
    for (int i = 0; i < n; ++i) {
        int garde = 0;
        int nb_inclus = 0;
        std::cin >> fichiers[i].nom >> garde >> nb_inclus;
        fichiers[i].a_une_garde = (garde == 1);
        fichiers[i].inclus.resize(nb_inclus);
        for (int j = 0; j < nb_inclus; ++j) {
            std::cin >> fichiers[i].inclus[j];
        }
    }

    std::vector<int> compte_sans(n, 0);
    std::vector<int> compte_avec(n, 0);
    std::vector<bool> deja_inclus(n, false);

    if (n > 0) {
        parcourir_sans_garde(0, fichiers, compte_sans);
        parcourir_avec_garde(0, fichiers, compte_avec, deja_inclus);
    }

    int total_sans = 0;
    int total_avec = 0;

    for (int i = 1; i < n; ++i) {
        std::cout << fichiers[i].nom << " " << compte_sans[i] << " " << compte_avec[i] << "\n";
        total_sans += compte_sans[i];
        total_avec += compte_avec[i];
    }

    std::cout << "TOTAL SANS " << total_sans << "\n";
    std::cout << "TOTAL AVEC " << total_avec << "\n";

    return 0;
}
