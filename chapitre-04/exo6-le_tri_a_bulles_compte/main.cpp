#include <iostream>
using namespace std;

long long trierParBulles(int t[], int n) {
    long long echanges = 0;
    for (int i = 0; i + 1 < n; i++) {
        for (int j = 0; j + 1 < n - i; j++) {
            if (t[j] > t[j + 1]) {
                int tmp = t[j];
                t[j] = t[j + 1];
                t[j + 1] = tmp;
                echanges++;
            }
        }
    }
    return echanges;
}

int main() {
    int n;
    cin >> n;
    int t[1000];
    for (int i = 0; i < n; i++) {
        cin >> t[i];
    }
    long long compte = trierParBulles(t, n);
    for (int i = 0; i < n; i++) {
        cout << t[i] << '\n';
    }
    cout << compte << '\n';
    return 0;
}