#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Liaison {
    std::string nom;
    bool est_axe = false;
    std::string touche_a; // touche unique (ACTION) ou toucheNegative (AXE)
    std::string touche_b; // touchePositive (AXE)
};

int main() {
    int nb_liaisons = 0;
    if (!(std::cin >> nb_liaisons)) {
        return 0;
    }

    std::vector<Liaison> liaisons(nb_liaisons);
    for (int i = 0; i < nb_liaisons; ++i) {
        std::string type;
        std::cin >> liaisons[i].nom >> type;

        if (type == "ACTION") {
            liaisons[i].est_axe = false;
            std::cin >> liaisons[i].touche_a;
        } else if (type == "AXE") {
            liaisons[i].est_axe = true;
            std::cin >> liaisons[i].touche_a >> liaisons[i].touche_b;
        }
    }

    int nb_images = 0;
    if (!(std::cin >> nb_images)) {
        return 0;
    }

    int activations = 0;
    int axes_non_nuls = 0;

    for (int img = 1; img <= nb_images; ++img) {
        int nb_touches = 0;
        std::cin >> nb_touches;

        std::set<std::string> enfoncees;
        for (int t = 0; t < nb_touches; ++t) {
            std::string touche;
            std::cin >> touche;
            enfoncees.insert(touche);
        }

        std::cout << "image " << img << "\n";

        for (const Liaison& l : liaisons) {
            if (!l.est_axe) {
                int valeur = (enfoncees.count(l.touche_a) > 0) ? 1 : 0;
                if (valeur == 1) {
                    ++activations;
                }
                std::cout << l.nom << " " << valeur << "\n";
            } else {
                int pos = (enfoncees.count(l.touche_b) > 0) ? 1 : 0;
                int neg = (enfoncees.count(l.touche_a) > 0) ? 1 : 0;
                int valeur = pos - neg;
                if (valeur != 0) {
                    ++axes_non_nuls;
                }
                std::cout << l.nom << " " << valeur << "\n";
            }
        }
    }

    std::cout << "ACTIVATIONS " << activations << "\n";
    std::cout << "AXES NON NULS " << axes_non_nuls << "\n";

    return 0;
}
