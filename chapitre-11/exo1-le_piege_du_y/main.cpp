#include <iostream>
using namespace std;

int main() {
    int largeur, hauteur, n;

    cin >> largeur >> hauteur;
    cin >> n;

    int dedans = 0;
    int horsEcran = 0;

    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;

        int ecranX = x;
        int ecranY = hauteur - 1 - y;

        cout << ecranX << " " << ecranY << endl;

        if (ecranX >= 0 && ecranX <= largeur - 1 &&
            ecranY >= 0 && ecranY <= hauteur - 1) {
            dedans++;
        } else {
            horsEcran++;
        }
    }

    cout << "DEDANS " << dedans << endl;
    cout << "HORS ECRAN " << horsEcran << endl;

    return 0;
}
