#include <iostream>

struct Point {
    long long x;
    long long y;
};

long long produitVectoriel(const Point& a, const Point& b, const Point& p) {
    return (b.x - a.x) * (p.y - a.y)
         - (b.y - a.y) * (p.x - a.x);
}

int main() {
    long long largeur, hauteur;
    Point a, b, c;

    if (!(std::cin >> largeur >> hauteur
                  >> a.x >> a.y
                  >> b.x >> b.y
                  >> c.x >> c.y)) {
        return 0;
    }

    const long long aire = produitVectoriel(a, b, c);
    long long pixels = 0;

    for (long long y = 0; y < hauteur; ++y) {
        for (long long x = 0; x < largeur; ++x) {
            bool dedans = false;

            if (aire != 0) {
                const Point p{x, y};
                const long long e1 = produitVectoriel(a, b, p);
                const long long e2 = produitVectoriel(b, c, p);
                const long long e3 = produitVectoriel(c, a, p);

                dedans = (e1 >= 0 && e2 >= 0 && e3 >= 0)
                      || (e1 <= 0 && e2 <= 0 && e3 <= 0);
            }

            if (dedans) {
                std::cout << '#';
                ++pixels;
            } else {
                std::cout << '.';
            }
        }
        std::cout << '\n';
    }

    std::cout << "PIXELS " << pixels << '\n';
    return 0;
}