=#include <iostream>

void tourner(int t[], int n, int k) {
    if (n <= 0) {
        return;
    }
    int decalage = k % n;
    if (decalage < 0) {
        decalage += n;
    }

    int aide[1000];
    for (int i = 0; i < n; i++) {
        aide[i] = t[i];
    }
    for (int i = 0; i < n; i++) {
        t[i] = aide[(i + decalage) % n];
    }
}

int main() {
    int t[1000];
    int n, k;
    std::cin >> n >> k;
    for (int i = 0; i < n; i++) {
        std::cin >> t[i];
    }

    tourner(t, n, k);
    for (int i = 0; i < n; i++) {
        std::cout << t[i] << '\n';
    }
    return 0;
}