
#include <iostream>
#include <string>
using namespace std;

int main() {
    string seuil;
    int nombre;

    cin >> seuil;
    cin >> nombre;

    int niveauSeuil = -1;

    if (seuil == "DEBUG") niveauSeuil = 0;
    else if (seuil == "INFO") niveauSeuil = 1;
    else if (seuil == "WARN") niveauSeuil = 2;
    else if (seuil == "ERROR") niveauSeuil = 3;

    int affiches = 0;
    int filtres = 0;

    for (int i = 0; i < nombre; i++) {
        string niveau, message;
        cin >> niveau >> message;

        int valeur = -1;

        if (niveau == "DEBUG") valeur = 0;
        else if (niveau == "INFO") valeur = 1;
        else if (niveau == "WARN") valeur = 2;
        else if (niveau == "ERROR") valeur = 3;

        if (niveauSeuil != -1 && valeur >= niveauSeuil) {
            cout << niveau << " " << message << endl;
            affiches++;
        } else {
            filtres++;
        }
    }

    cout << "AFFICHES " << affiches << endl;
    cout << "FILTRES " << filtres << endl;

    return 0;
}
