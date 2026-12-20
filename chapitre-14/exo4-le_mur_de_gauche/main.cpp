#include <iostream>
#include <string>

using namespace std;

long long floorDiv(long long a, long long b) {
    long long q = a / b;
    if (a % b != 0 && a < 0) {
        q--;
    }
    return q;
}

void simuler(const string& couloir, long long x, long long demi, long long v,
             long long n, bool tronque) {
    long long largeur = static_cast<long long>(couloir.size());
    long long sortie = 0;
    long long arrets = 0;

    for (long long pas = 0; pas < n; pas++) {
        x -= v;
        long long bord = x - demi;
        long long c = tronque ? bord / 1000 : floorDiv(bord, 1000);

        bool mur = (c < 0 || c >= largeur || couloir[c] == '#');
        if (mur) {
            x = (c + 1) * 1000 + demi;
            arrets++;
            bord = x - demi;
        }

        if (bord < 0) {
            long long s = 0 - bord;
            if (s > sortie) {
                sortie = s;
            }
        }
    }

    cout << (tronque ? "TRONQUE " : "PLANCHER ") << x << " SORTIE " << sortie
         << " ARRETS " << arrets << "\n";
}

int main() {
    string couloir;
    long long x = 0;
    long long demi = 0;
    long long v = 0;
    long long n = 0;
    cin >> couloir >> x >> demi >> v >> n;

    simuler(couloir, x, demi, v, n, true);
    simuler(couloir, x, demi, v, n, false);
    return 0;
}