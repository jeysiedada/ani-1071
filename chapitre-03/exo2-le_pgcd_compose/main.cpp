#include <iostream>

long long valeurAbsolue(long long x) {
    return x < 0 ? -x : x;
}

long long pgcd(long long a, long long b) {
    a = valeurAbsolue(a);
    b = valeurAbsolue(b);
    while (b != 0) {
        long long reste = a % b;
        a = b;
        b = reste;
    }
    return a;
}

long long ppcm(long long a, long long b) {
    if (a == 0 || b == 0) {
        return 0;
    }
    a = valeurAbsolue(a);
    b = valeurAbsolue(b);
    return a / pgcd(a, b) * b;
}

int main() {
    long long a, b;
    bool aLuUnCouple = false;
    while (std::cin >> a >> b) {
        aLuUnCouple = true;
        std::cout << pgcd(a, b) << '\n';
        std::cout << ppcm(a, b) << '\n';
    }
    if (!aLuUnCouple) {
        std::cout << "AUCUN\n";
    }
    return 0;
}