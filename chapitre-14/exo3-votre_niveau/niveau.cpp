#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int s = 0;
    int H = 0;
    cin >> s >> H;

    vector<string> lines(H);
    for (int i = 0; i < H; i++) {
        cin >> lines[i];
    }

    int W = static_cast<int>(lines[0].size());

    bool malForme = false;
    for (int i = 1; i < H; i++) {
        int len = static_cast<int>(lines[i].size());
        if (len != W) {
            cout << "LIGNE " << (i + 1) << " LONGUEUR " << len << "\n";
            malForme = true;
        }
    }
    if (malForme) {
        cout << "VERDICT MAL FORME\n";
        return 0;
    }

    int pieces = 0;
    for (const string& line : lines) {
        for (char c : line) {
            if (c == 'o') {
                pieces++;
            }
        }
    }

    cout << "TAILLE " << W << " " << H << "\n";
    cout << "PIECES " << pieces << "\n";

    const string& avant = lines[H - 2];
    const string& derniere = lines[H - 1];

    int sauts = 0;
    bool ouvertExiste = false;
    bool tropLarge = false;

    int i = 0;
    while (i < W) {
        if (avant[i] != '.') {
            i++;
            continue;
        }
        int a = i;
        while (i < W && avant[i] == '.') {
            i++;
        }
        int b = i - 1;

        bool ouvert = true;
        for (int c = a; c <= b; c++) {
            if (derniere[c] != '.') {
                ouvert = false;
            }
        }

        cout << "TROU " << a << " " << b << (ouvert ? " OUVERT" : " BOUCHE") << "\n";

        if (ouvert) {
            ouvertExiste = true;
            int largeur = b - a + 1;
            if (largeur == s) {
                sauts++;
            }
            if (largeur > s) {
                tropLarge = true;
            }
        }
    }

    cout << "SAUTS PRECIS " << sauts << "\n";
    if (!ouvertExiste) {
        cout << "VERDICT SANS DANGER\n";
    } else if (tropLarge) {
        cout << "VERDICT INFRANCHISSABLE\n";
    } else {
        cout << "VERDICT FRANCHISSABLE\n";
    }
    return 0;
}