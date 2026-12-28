#include <cstdlib>
#include <iostream>

int main() {
    long long pas = 0;
    int n = 0;
    if (!(std::cin >> pas >> n)) {
        return 0;
    }

    long long position = 0;
    long long deplacement = 0;
    int immobile = 0;

    for (int i = 0; i < n; ++i) {
        int gauche = 0;
        int droite = 0;
        std::cin >> gauche >> droite;

        int axe = droite - gauche;
        long long delta = static_cast<long long>(axe) * pas;

        position += delta;
        deplacement += std::llabs(delta);

        if (axe == 0) {
            ++immobile;
        }

        std::cout << axe << " " << position << "\n";
    }

    std::cout << "DEPLACEMENT " << deplacement << "\n";
    std::cout << "IMMOBILE " << immobile << "\n";

    return 0;
}
