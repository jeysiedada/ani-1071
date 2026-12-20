#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    long long impulsion = 0;
    long long gravite = 0;
    int p = 0;
    cin >> impulsion >> gravite >> p;

    vector<long long> plateformes(p);
    for (int i = 0; i < p; i++) {
        cin >> plateformes[i];
    }

    int n = 0;
    cin >> n;
    string touches;
    if (n > 0) {
        cin >> touches;
    }

    long long hauteur = 0;
    long long vitesse = 0;
    bool pose = true;
    long long plusHaute = -1;

    for (int pas = 1; pas <= n; pas++) {
        if (touches[pas - 1] == '1' && pose) {
            vitesse = impulsion;
        }
        vitesse -= gravite;

        long long avant = hauteur;
        hauteur += vitesse;

        bool atterri = false;
        long long niveau = 0;
        if (vitesse < 0) {
            for (long long q : plateformes) {
                if (avant >= q && hauteur <= q) {
                    if (!atterri || q > niveau) {
                        niveau = q;
                        atterri = true;
                    }
                }
            }
        }

        if (atterri) {
            hauteur = niveau;
            vitesse = 0;
            pose = true;
            if (niveau > plusHaute) {
                plusHaute = niveau;
            }
        } else if (hauteur <= 0) {
            hauteur = 0;
            vitesse = 0;
            pose = true;
        } else {
            pose = false;
        }

        cout << pas << " " << hauteur << " " << (pose ? "POSE" : "AIR") << "\n";
    }

    if (plusHaute < 0) {
        cout << "PLUS HAUTE AUCUNE\n";
    } else {
        cout << "PLUS HAUTE " << plusHaute << "\n";
    }
    return 0;
}