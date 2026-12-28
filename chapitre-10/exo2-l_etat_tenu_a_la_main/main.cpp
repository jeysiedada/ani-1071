#include <iostream>
#include <set>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::set<std::string> enfoncees;
    int oublis = 0;

    for (int i = 0; i < n; ++i) {
        std::string type;
        std::cin >> type;

        if (type == "BAS") {
            std::string touche;
            std::cin >> touche;
            enfoncees.insert(touche);
        } else if (type == "HAUT") {
            std::string touche;
            std::cin >> touche;
            enfoncees.erase(touche);
        } else if (type == "QUESTION") {
            std::string touche;
            std::cin >> touche;
            if (enfoncees.count(touche) > 0) {
                std::cout << "oui\n";
            } else {
                std::cout << "non\n";
            }
        } else if (type == "FOCUS_PERDU") {
            oublis += static_cast<int>(enfoncees.size());
            enfoncees.clear();
        }
    }

    std::cout << "ENFONCEES " << enfoncees.size() << "\n";
    std::cout << "OUBLIS " << oublis << "\n";

    return 0;
}
