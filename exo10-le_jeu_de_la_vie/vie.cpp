#include <iostream>
#include <fstream>
#include <vector>
#include <utility>

int voisinsVivants(const char g[], int largeur, int hauteur, int x, int y) {
    int compteur = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue;
            }

            int nx = x + dx;
            int ny = y + dy;

            // Regle de bord : hors de la grille = cellule morte
            if (nx >= 0 && nx < largeur && ny >= 0 && ny < hauteur) {
                if (g[ny * largeur + nx] == '#') {
                    compteur++;
                }
            }
        }
    }

    return compteur;
}

void afficherGrille(std::ostream& out, const char g[], int largeur, int hauteur) {
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            out << g[y * largeur + x];
        }
        out << '\n';
    }
}

int main() {
    int largeur = 20;
    int hauteur = 20;

    // Lecture optionnelle de la largeur et de la hauteur au depart
    if (std::cin >> largeur >> hauteur) {
        if (largeur < 20) largeur = 20;
        if (hauteur < 20) hauteur = 20;
    }

    int taille = largeur * hauteur;
    std::vector<char> courante(taille, '.');
    std::vector<char> suivante(taille, '.');

    // Planeur : .#. / ..# / ###
    courante[1 * largeur + 2] = '#';
    courante[2 * largeur + 3] = '#';
    courante[3 * largeur + 1] = '#';
    courante[3 * largeur + 2] = '#';
    courante[3 * largeur + 3] = '#';

    std::ofstream fichier("generations.txt");

    int nbGenerations = 10;
    for (int gen = 0; gen < nbGenerations; gen++) {
        std::cout << "generation " << gen << '\n';
        afficherGrille(std::cout, courante.data(), largeur, hauteur);

        if (fichier.is_open()) {
            fichier << "generation " << gen << '\n';
            afficherGrille(fichier, courante.data(), largeur, hauteur);
        }

        // Calcul de la generation suivante dans la seconde grille
        for (int y = 0; y < hauteur; y++) {
            for (int x = 0; x < largeur; x++) {
                int idx = y * largeur + x;
                int v = voisinsVivants(courante.data(), largeur, hauteur, x, y);

                if (courante[idx] == '#') {
                    if (v == 2 || v == 3) {
                        suivante[idx] = '#';
                    } else {
                        suivante[idx] = '.';
                    }
                } else {
                    if (v == 3) {
                        suivante[idx] = '#';
                    } else {
                        suivante[idx] = '.';
                    }
                }
            }
        }

        // Echange des deux grilles pour la generation suivante
        std::swap(courante, suivante);
    }

    if (fichier.is_open()) {
        fichier.close();
    }

    return 0;
}