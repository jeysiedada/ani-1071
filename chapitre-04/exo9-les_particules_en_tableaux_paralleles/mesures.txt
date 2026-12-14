#include <chrono>
#include <fstream>
#include <iostream>
using namespace std;
using namespace std::chrono;

const int N = 10000;
const int TOURS = 1000;

struct Particule {
    float x, y;
    float vx, vy;
    int vie;
    int couleur;
};

Particule ps[N];

float px[N], py[N], pvx[N], pvy[N];
int pvie[N], pcouleur[N];

void initialiser() {
    for (int i = 0; i < N; i++) {
        float x = (float)i;
        float y = (float)(2 * i);
        float vx = (float)(i % 7 - 3);
        float vy = (float)(i % 5 - 2);
        ps[i] = {x, y, vx, vy, 5000, i % 4};
        px[i] = x;
        py[i] = y;
        pvx[i] = vx;
        pvy[i] = vy;
        pvie[i] = 5000;
        pcouleur[i] = i % 4;
    }
}

void positionStructures() {
    for (int t = 0; t < TOURS; t++) {
        for (int i = 0; i < N; i++) {
            ps[i].x += ps[i].vx;
            ps[i].y += ps[i].vy;
        }
    }
}

void vieStructures() {
    for (int t = 0; t < TOURS; t++) {
        for (int i = 0; i < N; i++) {
            ps[i].vie--;
        }
    }
}

void positionParalleles() {
    for (int t = 0; t < TOURS; t++) {
        for (int i = 0; i < N; i++) {
            px[i] += pvx[i];
            py[i] += pvy[i];
        }
    }
}

void vieParalleles() {
    for (int t = 0; t < TOURS; t++) {
        for (int i = 0; i < N; i++) {
            pvie[i]--;
        }
    }
}

double controleStructures() {
    double somme = 0;
    for (int i = 0; i < N; i++) {
        somme += ps[i].x + ps[i].y + ps[i].vie;
    }
    return somme;
}

double controleParalleles() {
    double somme = 0;
    for (int i = 0; i < N; i++) {
        somme += px[i] + py[i] + pvie[i];
    }
    return somme;
}

void mesurer(ofstream& sortie, const char* disposition, const char* boucle,
             void (*boucleAMesurer)()) {
    for (int essai = 1; essai <= 3; essai++) {
        auto debut = steady_clock::now();
        boucleAMesurer();
        auto fin = steady_clock::now();
        long long us = duration_cast<microseconds>(fin - debut).count();
        sortie << disposition << ", " << boucle << ", essai " << essai
               << " : " << us << " us\n";
    }
}

int main() {
    initialiser();
    ofstream sortie("mesures.txt");
    mesurer(sortie, "structures", "position", positionStructures);
    mesurer(sortie, "structures", "vie", vieStructures);
    mesurer(sortie, "paralleles", "position", positionParalleles);
    mesurer(sortie, "paralleles", "vie", vieParalleles);

    // Les deux dispositions doivent donner le même résultat.
    // Afficher ce contrôle empêche aussi le compilateur de supprimer les boucles.
    double a = controleStructures();
    double b = controleParalleles();
    cout << "controle structures : " << a << '\n';
    cout << "controle paralleles : " << b << '\n';
    cout << (a == b ? "memes resultats" : "RESULTATS DIFFERENTS") << '\n';
    return 0;
}