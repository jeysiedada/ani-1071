#include <iostream>
#include <vec2.h>

int main() {
    ani::Vec2 u{3.0f, 4.0f};
    ani::Vec2 v{1.0f, -2.0f};

    ani::Vec2 somme = ani::additionner(u, v);
    ani::Vec2 produit = ani::multiplier(u, 2.0f);
    float n2 = ani::norme_carree(u);

    std::cout << "Somme : (" << somme.x << ", " << somme.y << ")\n";
    std::cout << "Produit : (" << produit.x << ", " << produit.y << ")\n";
    std::cout << "Norme carree : " << n2 << "\n";

    return 0;
}
