#include <iostream>
#include <string>

using namespace std;

int main() {
    int k = 0;
    int d = 0;
    int n = 0;
    cin >> k >> d >> n;

    int coyote = 0;
    int volRestant = 0;
    int sauts = 0;
    int refus = 0;

    for (int pas = 1; pas <= n; pas++) {
        char dessous = 0;
        int touche = 0;
        cin >> dessous >> touche;

        cout << pas << " ";

        if (volRestant > 0) {
            volRestant--;
            cout << "VOL\n";
            continue;
        }

        bool auSol = (dessous == 's');
        if (auSol) {
            coyote = k;
        } else if (coyote > 0) {
            coyote--;
        }

        if (touche == 1 && (auSol || coyote > 0)) {
            cout << "SAUTE\n";
            coyote = 0;
            volRestant = d;
            sauts++;
        } else if (touche == 1) {
            cout << "REFUSE\n";
            refus++;
        } else if (auSol) {
            cout << "SOL\n";
        } else {
            cout << "CHUTE\n";
        }
    }

    cout << "SAUTS " << sauts << " REFUS " << refus << "\n";
    return 0;
}