
#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    const int COLONNES = 40;
    const int LIGNES = 20;

    const double hauteur = 10.0;
    const double gravite = -9.81;
    const double dt = 0.1;

    double y[100];
    double v = 0.0;
    int n = 0;

    // Simulation de la chute
    y[n++] = hauteur;

    double position = hauteur;

    while (position > 0 && n < 100)
    {
        v += gravite * dt;
        position += v * dt;

        if (position > 0)
        {
            y[n++] = position;
        }
    }

    // Création de la grille
    char grille[LIGNES][COLONNES];

    for (int i = 0; i < LIGNES; i++)
    {
        for (int j = 0; j < COLONNES; j++)
        {
            grille[i][j] = ' ';
        }
    }

    // Projection des positions dans la grille
    for (int i = 0; i < n; i++)
    {
        int colonne = i * (COLONNES - 1) / (n - 1);

        int ligne = LIGNES - 1 -
            (int)round(y[i] * (LIGNES - 1) / hauteur);

        if (ligne < 0) ligne = 0;
        if (ligne >= LIGNES) ligne = LIGNES - 1;

        grille[ligne][colonne] = '*';
    }

    // Affichage de la trajectoire
    for (int i = 0; i < LIGNES; i++)
    {
        for (int j = 0; j < COLONNES; j++)
        {
            cout << grille[i][j];
        }
        cout << endl;
    }

    return 0;
}
