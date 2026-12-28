#include <iostream>
#include <string>
#include <vector>

struct Projet {
    std::string nom;
    std::vector<std::string> dependances;
    bool construit = false;
};

int trouver_index(const std::vector<Projet>& projets, const std::string& nom) {
    for (std::size_t i = 0; i < projets.size(); ++i) {
        if (projets[i].nom == nom) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Projet> projets(n);
    for (int i = 0; i < n; ++i) {
        int nb_deps = 0;
        std::cin >> projets[i].nom >> nb_deps;
        projets[i].dependances.resize(nb_deps);
        for (int j = 0; j < nb_deps; ++j) {
            std::cin >> projets[i].dependances[j];
        }
    }

    std::vector<std::string> ordre;
    bool cycle = false;

    while (static_cast<int>(ordre.size()) < n) {
        int choisi = -1;

        for (int i = 0; i < n; ++i) {
            if (projets[i].construit) {
                continue;
            }

            bool pret = true;
            for (const std::string& dep : projets[i].dependances) {
                int idx_dep = trouver_index(projets, dep);
                if (idx_dep != -1 && !projets[idx_dep].construit) {
                    pret = false;
                    break;
                }
            }

            if (pret) {
                choisi = i;
                break;
            }
        }

        if (choisi == -1) {
            cycle = true;
            break;
        }

        projets[choisi].construit = true;
        ordre.push_back(projets[choisi].nom);
    }

    if (cycle) {
        std::cout << "CYCLE\n";
        std::cout << "PROJETS 0\n";
    } else {
        for (const std::string& nom_projet : ordre) {
            std::cout << nom_projet << "\n";
        }
        std::cout << "PROJETS " << ordre.size() << "\n";
    }

    return 0;
}
