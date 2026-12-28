#include <iostream>

int main() {
    long long taille_pas = 0;
    long long plafond = 0;
    int n = 0;
    if (!(std::cin >> taille_pas >> plafond >> n)) {
        return 0;
    }

    long long seau_avec = 0;
    long long seau_sans = 0;

    long long total_avec = 0;
    long long total_sans = 0;
    int plafonnages = 0;

    for (int i = 1; i <= n; ++i) {
        long long duree = 0;
        std::cin >> duree;

        long long duree_plafonnee = duree;
        if (duree > plafond) {
            duree_plafonnee = plafond;
            ++plafonnages;
        }

        seau_avec += duree_plafonnee;
        seau_sans += duree;

        long long pas_avec = 0;
        long long pas_sans = 0;

        if (taille_pas > 0) {
            while (seau_avec >= taille_pas) {
                seau_avec -= taille_pas;
                ++pas_avec;
            }
            while (seau_sans >= taille_pas) {
                seau_sans -= taille_pas;
                ++pas_sans;
            }
        }

        total_avec += pas_avec;
        total_sans += pas_sans;

        std::cout << i << " " << pas_avec << " " << pas_sans << "\n";
    }

    std::cout << "AVEC " << total_avec << "\n";
    std::cout << "SANS " << total_sans << "\n";
    std::cout << "PLAFONNAGES " << plafonnages << "\n";
    std::cout << "DETTE " << seau_sans << "\n";

    return 0;
}
