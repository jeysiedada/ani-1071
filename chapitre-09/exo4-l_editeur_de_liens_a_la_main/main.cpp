#include <iostream>
#include <string>
#include <vector>

struct SymboleDefini {
    std::string nom;
    bool est_static;
};

struct Fichier {
    std::string nom;
    std::vector<SymboleDefini> definis;
    std::vector<std::string> employes;
};

bool contient(const std::vector<std::string>& liste, const std::string& valeur) {
    for (const std::string& element : liste) {
        if (element == valeur) {
            return true;
        }
    }
    return false;
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Fichier> fichiers(n);
    std::vector<std::string> globaux;
    std::vector<std::string> doubles;

    for (int i = 0; i < n; ++i) {
        int nb_definis = 0;
        std::cin >> fichiers[i].nom >> nb_definis;
        fichiers[i].definis.resize(nb_definis);

        for (int j = 0; j < nb_definis; ++j) {
            int drapeau = 0;
            std::cin >> fichiers[i].definis[j].nom >> drapeau;
            fichiers[i].definis[j].est_static = (drapeau == 1);

            if (!fichiers[i].definis[j].est_static) {
                const std::string& nom_symbole = fichiers[i].definis[j].nom;
                if (contient(globaux, nom_symbole)) {
                    if (!contient(doubles, nom_symbole)) {
                        doubles.push_back(nom_symbole);
                    }
                } else {
                    globaux.push_back(nom_symbole);
                }
            }
        }

        int nb_employes = 0;
        std::cin >> nb_employes;
        fichiers[i].employes.resize(nb_employes);
        for (int j = 0; j < nb_employes; ++j) {
            std::cin >> fichiers[i].employes[j];
        }
    }

    std::vector<std::string> indefinis;

    for (int i = 0; i < n; ++i) {
        for (const std::string& nom_emp : fichiers[i].employes) {
            bool trouve_localement = false;
            for (const SymboleDefini& def : fichiers[i].definis) {
                if (def.nom == nom_emp) {
                    trouve_localement = true;
                    break;
                }
            }

            if (!trouve_localement && !contient(globaux, nom_emp)) {
                if (!contient(indefinis, nom_emp)) {
                    indefinis.push_back(nom_emp);
                }
            }
        }
    }

    for (const std::string& nom_indef : indefinis) {
        std::cout << "INDEFINI " << nom_indef << "\n";
    }

    for (const std::string& nom_dbl : doubles) {
        std::cout << "DOUBLE " << nom_dbl << "\n";
    }

    std::cout << "INDEFINIS " << indefinis.size() << "\n";
    std::cout << "DOUBLES " << doubles.size() << "\n";

    if (indefinis.empty() && doubles.empty()) {
        std::cout << "VERDICT LIE\n";
    } else {
        std::cout << "VERDICT ECHEC\n";
    }

    return 0;
}
