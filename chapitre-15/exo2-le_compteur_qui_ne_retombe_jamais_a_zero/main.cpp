#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    int n = 0;
    std::cin >> n;

    std::map<std::string, long long> compteurs;
    std::vector<std::string> ordre;

    const auto retirer = [&compteurs](const std::string& nom) {
        if (compteurs[nom] > 0) {
            --compteurs[nom];
        }
    };

    for (int i = 0; i < n; ++i) {
        std::string geste;
        std::string a;
        std::cin >> geste >> a;

        if (geste == "CREER") {
            if (compteurs.count(a) == 0) {
                compteurs[a] = 1;
                ordre.push_back(a);
            } else {
                ++compteurs[a];
            }
        } else if (geste == "SORT") {
            if (compteurs.count(a) != 0) {
                retirer(a);
            }
        } else {
            std::string b;
            std::cin >> b;
            if (compteurs.count(a) == 0 || compteurs.count(b) == 0) {
                continue;
            }
            if (geste == "TIENT") {
                ++compteurs[b];
            } else if (geste == "LACHE") {
                retirer(b);
            }
        }
    }

    long long fuites = 0;
    long long perdus = 0;
    for (const std::string& nom : ordre) {
        const long long valeur = compteurs[nom];
        std::cout << nom << ' ' << valeur << (valeur == 0 ? " LIBERE" : " FUITE") << '\n';
        if (valeur > 0) {
            ++fuites;
            perdus += valeur;
        }
    }
    std::cout << "FUITES " << fuites << '\n';
    std::cout << "PERDUS " << perdus << '\n';
    return 0;
}
