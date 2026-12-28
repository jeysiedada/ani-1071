#include <iostream>
#include <string>
#include <vector>

struct Cible {
    std::string nom;
    int date = -1;
    std::vector<std::string> dependances;
    bool a_reconstruire = false;
};

int trouver_index(const std::vector<Cible>& cibles, const std::string& nom) {
    for (std::size_t i = 0; i < cibles.size(); ++i) {
        if (cibles[i].nom == nom) {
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

    std::vector<Cible> cibles(n);
    for (int i = 0; i < n; ++i) {
        int nb_deps = 0;
        std::cin >> cibles[i].nom >> cibles[i].date >> nb_deps;
        cibles[i].dependances.resize(nb_deps);
        for (int j = 0; j < nb_deps; ++j) {
            std::cin >> cibles[i].dependances[j];
        }
    }

    int nb_a_reconstruire = 0;
    int nb_a_jour = 0;

    for (int i = 0; i < n; ++i) {
        if (cibles[i].date == -1) {
            cibles[i].a_reconstruire = true;
        } else {
            for (const std::string& dep : cibles[i].dependances) {
                int idx_dep = trouver_index(cibles, dep);
                if (idx_dep != -1) {
                    if (cibles[idx_dep].a_reconstruire || cibles[idx_dep].date > cibles[i].date) {
                        cibles[i].a_reconstruire = true;
                        break;
                    }
                }
            }
        }

        if (cibles[i].a_reconstruire) {
            std::cout << cibles[i].nom << " A RECONSTRUIRE\n";
            ++nb_a_reconstruire;
        } else {
            std::cout << cibles[i].nom << " A JOUR\n";
            ++nb_a_jour;
        }
    }

    std::cout << "A RECONSTRUIRE " << nb_a_reconstruire << "\n";
    std::cout << "A JOUR " << nb_a_jour << "\n";

    return 0;
}
