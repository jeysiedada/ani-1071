#include <iostream>
#include <string>

using namespace std;

int main() {
    long long impulsion = 0;
    long long gravite = 0;
    int n = 0;
    cin >> impulsion >> gravite >> n;

    string meilleurNom;
    long long meilleureHauteur = -1;

    for (int i = 0; i < n; i++) {
        string nom;
        string touches;
        cin >> nom >> touches;

        long long hauteur = 0;
        long long vitesse = 0;
        bool pose = true;
        long long maximum = 0;
        int sauts = 0;

        for (char t : touches) {
            if (t == '1' && pose) {
                vitesse = impulsion;
                sauts++;
            } else if (t == '0' && vitesse > 0) {
                vitesse /= 2;
            }

            vitesse -= gravite;
            hauteur += vitesse;

            if (hauteur <= 0) {
                hauteur = 0;
                vitesse = 0;
                pose = true;
            } else {
                pose = false;
            }

            if (hauteur > maximum) {
                maximum = hauteur;
            }
        }

        cout << nom << " HAUTEUR " << maximum << " SAUTS " << sauts << "\n";

        if (maximum > meilleureHauteur) {
            meilleureHauteur = maximum;
            meilleurNom = nom;
        }
    }

    if (n == 0) {
        cout << "PLUS HAUT AUCUN\n";
    } else {
        cout << "PLUS HAUT " << meilleurNom << "\n";
    }
    return 0;
}