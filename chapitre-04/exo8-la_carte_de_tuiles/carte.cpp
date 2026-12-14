#include <fstream>
#include <iostream>
#include <string>
using namespace std;

char tuile(const char carte[], int largeur, int x, int y) {
    return carte[y * largeur + x];
}

int compter(const char carte[], int largeur, int hauteur, char quoi) {
    int total = 0;
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            if (tuile(carte, largeur, x, y) == quoi) {
                total++;
            }
        }
    }
    return total;
}

int main() {
    ifstream fichier("carte.txt");
    int largeur = 0;
    int hauteur = 0;
    fichier >> largeur >> hauteur;
    if (!fichier || largeur <= 0 || hauteur <= 0 || largeur * hauteur > 1000) {
        return 1;
    }

    char carte[1000];
    for (int y = 0; y < hauteur; y++) {
        string ligne;
        fichier >> ligne;
        for (int x = 0; x < largeur; x++) {
            carte[y * largeur + x] = ligne[x];
        }
    }

    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            cout << tuile(carte, largeur, x, y);
        }
        cout << '\n';
    }

    cout << "sol . : " << compter(carte, largeur, hauteur, '.') << '\n';
    cout << "mur # : " << compter(carte, largeur, hauteur, '#') << '\n';
    cout << "eau ~ : " << compter(carte, largeur, hauteur, '~') << '\n';
    cout << "tuile en 3,2 : " << tuile(carte, largeur, 3, 2) << '\n';
    return 0;
}