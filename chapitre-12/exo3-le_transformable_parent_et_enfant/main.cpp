#include <iostream>
#include <string>
#include <unordered_map>

struct Objet {
    long long xMonde;
    long long yMonde;
    long long echelleMonde;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::unordered_map<std::string, Objet> objetsDeclares;
    int nombreRacines = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string nomParent;
        long long xLocal = 0;
        long long yLocal = 0;
        long long echelleLocale = 0;

        std::cin >> nom >> nomParent >> xLocal >> yLocal >> echelleLocale;

        Objet courant{};

        // Vérifie si l'objet n'a pas de parent ("-") ou si son parent n'a pas encore été déclaré
        auto itParent = objetsDeclares.find(nomParent);
        if (nomParent == "-" || itParent == objetsDeclares.end()) {
            courant.xMonde = xLocal;
            courant.yMonde = yLocal;
            courant.echelleMonde = echelleLocale;
            nombreRacines++;
        } else {
            const Objet& parent = itParent->second;
            courant.echelleMonde = (parent.echelleMonde * echelleLocale) / 1000;
            courant.xMonde = parent.xMonde + (parent.echelleMonde * xLocal) / 1000;
            courant.yMonde = parent.yMonde + (parent.echelleMonde * yLocal) / 1000;
        }

        objetsDeclares[nom] = courant;

        std::cout << nom << " " 
                  << courant.xMonde << " " 
                  << courant.yMonde << " " 
                  << courant.echelleMonde << "\n";
    }

    std::cout << "RACINES " << nombreRacines << "\n";

    return 0;
}