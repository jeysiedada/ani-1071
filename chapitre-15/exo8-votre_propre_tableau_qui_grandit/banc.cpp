#include <cassert>
#include <iostream>

#include "tableau.h"

static void mesurer(const char* regle, Tableau tableau) {
    const int insertions = 10000;
    for (int i = 0; i < insertions; ++i) {
        tableau.ajouter(i);
    }
    std::cout << "regle : " << regle << ", insertions : " << insertions
              << ", agrandissements : " << tableau.agrandissements()
              << ", copies : " << tableau.copies() << '\n';
}

static void verifier() {
    Tableau a;
    a.ajouter(1);
    a.ajouter(2);
    a.ajouter(3);
    assert(a.taille() == 3 && a.capacite() == 4 && a.lire(2) == 3);

    Tableau b(a);  // copie
    Tableau c;
    c = a;  // affectation
    c = c;  // auto-affectation
    a.vider();
    assert(a.taille() == 0 && a.capacite() == 4);
    assert(b.taille() == 3 && b.lire(0) == 1);
    assert(c.taille() == 3 && c.lire(1) == 2);
}

int main() {
    verifier();
    mesurer("double", Tableau(1, 0));
    mesurer("pas10", Tableau(10, 10));
    return 0;
}
