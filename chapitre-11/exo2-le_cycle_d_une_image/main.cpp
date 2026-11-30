#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;

    bool trameOuverte = false;
    int dessinsEnAttente = 0;
    int images = 0;
    int perdus = 0;

    for (int i = 0; i < n; ++i) {
        string operation;
        cin >> operation;

        if (operation == "CLEAR") {
            if (trameOuverte) {
                perdus += dessinsEnAttente;
                dessinsEnAttente = 0;
                cout << "rouverte\n";
            } else {
                trameOuverte = true;
                dessinsEnAttente = 0;
                cout << "ouverte\n";
            }
        }
        else if (operation == "DESSIN") {
            if (trameOuverte) {
                ++dessinsEnAttente;
                cout << "dessine\n";
            } else {
                ++perdus;
                cout << "perdu\n";
            }
        }
        else if (operation == "DISPLAY") {
            if (trameOuverte) {
                ++images;
                dessinsEnAttente = 0;
                trameOuverte = false;
                cout << "presentee\n";
            } else {
                cout << "ignoree\n";
            }
        }
    }

    // Les dessins encore en attente à la fin du programme sont perdus.
    perdus += dessinsEnAttente;

    cout << "IMAGES " << images << '\n';
    cout << "PERDUS " << perdus << '\n';

    return 0;
}