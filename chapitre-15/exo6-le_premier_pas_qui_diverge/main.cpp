#include <cstdlib>
#include <iostream>

int main() {
    long long tolerance = 0;
    long long n = 0;
    std::cin >> tolerance >> n;

    long long premier = 0;
    long long divergents = 0;
    long long ecartFinal = 0;
    for (long long pas = 1; pas <= n; ++pas) {
        long long original = 0;
        long long rejeu = 0;
        std::cin >> original >> rejeu;
        const long long ecart = std::llabs(original - rejeu);
        ecartFinal = ecart;
        if (ecart > tolerance) {
            std::cout << pas << ' ' << original << ' ' << rejeu << ' ' << ecart << '\n';
            if (premier == 0) {
                premier = pas;
            }
            ++divergents;
        }
    }

    std::cout << "PREMIER " << premier << '\n';
    std::cout << "DIVERGENTS " << divergents << '\n';
    std::cout << "ECART FINAL " << ecartFinal << '\n';
    return 0;
}
