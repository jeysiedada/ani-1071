#include <algorithm>
#include <iostream>

int main() {
    long long rouge, vert, bleu;
    long long lx, ly, lz;
    long long nombreSurfaces;

    if (!(std::cin >> rouge >> vert >> bleu
                  >> lx >> ly >> lz
                  >> nombreSurfaces)) {
        return 0;
    }

    long long eclairees = 0;
    long long sombres = 0;

    for (long long i = 0; i < nombreSurfaces; ++i) {
        long long nx, ny, nz;
        std::cin >> nx >> ny >> nz;

        long long lumiere = (nx * lx + ny * ly + nz * lz) / 1000;
        lumiere = std::max(0LL, lumiere);

        const long long rougeEclaire = std::clamp(rouge * lumiere / 1000, 0LL, 255LL);
        const long long vertEclaire = std::clamp(vert * lumiere / 1000, 0LL, 255LL);
        const long long bleuEclaire = std::clamp(bleu * lumiere / 1000, 0LL, 255LL);

        std::cout << lumiere << ' ' << rougeEclaire << ' '
                  << vertEclaire << ' ' << bleuEclaire << '\n';

        if (lumiere > 0) {
            ++eclairees;
        } else {
            ++sombres;
        }
    }

    std::cout << "ECLAIREES " << eclairees << '\n';
    std::cout << "SOMBRES " << sombres << '\n';
    return 0;
}