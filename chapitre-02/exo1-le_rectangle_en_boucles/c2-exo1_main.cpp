#include <cstdio>

int main() {
    const int lignes = 12;
    const int colonnes = 40;

    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            if (i == 0 || i == lignes - 1 || j == 0 || j == colonnes - 1) {
                std::printf("#");
            } else {
                std::printf(" ");
            }
        }
        std::printf("\n");
    }

    return 0;
}
