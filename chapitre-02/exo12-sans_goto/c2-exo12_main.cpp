#include <iostream>

int main() {
    int n = 1;

    while (n <= 20) {
        if (n % 3 != 0) {
            std::cout << n << ' ';
        }
        ++n;
    }

    std::cout << '\n';
    return 0;
}