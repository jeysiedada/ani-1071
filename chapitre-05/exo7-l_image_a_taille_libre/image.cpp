#include <iostream>

// Réserve l * h caractères sur le tas, remplis d'espaces.
// Celui qui appelle creerImage devient responsable de la rendre.
char* creerImage(int l, int h) {
    char* img = new char[l * h];
    for (int i = 0; i < l * h; i++) {
        img[i] = ' ';
    }
    return img;
}

void detruireImage(char* img) {
    delete[] img;
}

// Hors de l'image, ne fait rien.
void point(char* img, int l, int h, int x, int y, char c) {
    if (x < 0 || x >= l || y < 0 || y >= h) {
        return;
    }
    img[y * l + x] = c;
}

void afficher(const char* img, int l, int h) {
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < l; x++) {
            std::cout << img[y * l + x];
        }
        std::cout << "\n";
    }
}

// Cercle centré, rayon choisi d'après la hauteur : r = h / 2 - 1.
void cercle(char* img, int l, int h) {
    int cx = l / 2;
    int cy = h / 2;
    int r = h / 2 - 1;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < l; x++) {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx + dy * dy <= r * r) {
                point(img, l, h, x, y, '#');
            }
        }
    }
}

int main() {
    int tailles[2][2] = {{30, 10}, {80, 24}};
    for (int k = 0; k < 2; k++) {
        int l = tailles[k][0];
        int h = tailles[k][1];
        char* img = creerImage(l, h);   // main devient propriétaire
        cercle(img, l, h);
        afficher(img, l, h);
        detruireImage(img);             // main rend l'image, une seule fois
    }
    return 0;
}