#include <iostream>

int main() {
    long long entier;
    if (!(std::cin >> entier)) {
        return 0;
    }

    std::cout << entier * 2 << '\n';
    return 0;
}