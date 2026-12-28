#include <iostream>

int main() {
    long long taille_pas = 0;
    int n = 0;
    if (!(std::cin >> taille_pas >> n)) {
        return 0;
    }

    long long seau = 0;
    long long pas_total = 0;

    for (int i = 1; i <= n; ++i) {
        long long duree = 0;
        std::cin >> duree;

        seau += duree;
        long long pas_image = 0;

        if (taille_pas > 0) {
            while (seau >= taille_pas) {
                seau -= taille_pas;
                ++pas_image;
            }
        }

        pas_total += pas_image;
        std::cout << i << " " << pas_image << " " << seau << "\n";
    }

    std::cout << "PAS TOTAL " << pas_total << "\n";
    std::cout << "RESTE FINAL " << seau << "\n";

    return 0;
}
