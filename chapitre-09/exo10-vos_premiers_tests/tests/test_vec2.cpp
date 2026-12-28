#include <vec2.h>
// Inclure l'en-tete du moteur de test (ex: <NKTest/NkTest.h> ou selon votre configuration)

namespace ani {

int clamp(int valeur, int min_val, int max_val) {
    if (valeur < min_val) {
        return min_val;
    }
    if (valeur > max_val) {
        return max_val;
    }
    return valeur;
}

} // namespace ani

// Cas 1 : valeur nominale a l'interieur de l'intervalle
TEST(clamp_valeur_nominale) {
    ASSERT_EQUAL(5, ani::clamp(5, 0, 10));
}

// Cas 2 : valeur strictement en dessous de la borne inferieure
TEST(clamp_sous_minimum) {
    ASSERT_EQUAL(0, ani::clamp(-4, 0, 10));
}

// Cas 3 : valeur strictement au-dessus de la borne superieure
TEST(clamp_sur_maximum) {
    ASSERT_EQUAL(10, ani::clamp(15, 0, 10));
}

// Cas 4 (Bord bas) : valeur exactement egale au minimum
TEST(clamp_bord_bas) {
    ASSERT_EQUAL(0, ani::clamp(0, 0, 10));
}

// Cas 5 (Bord haut) : valeur exactement egale au maximum
TEST(clamp_bord_haut) {
    ASSERT_EQUAL(10, ani::clamp(10, 0, 10));
}

// Cas 6 (Cas degenere) : minimum egal au maximum (intervalle reduit a un point)
TEST(clamp_cas_degenere) {
    ASSERT_EQUAL(7, ani::clamp(3, 7, 7));
    ASSERT_EQUAL(7, ani::clamp(12, 7, 7));
}

// Cas 7 (Flottant) : comparaison avec tolerance via ASSERT_NEAR
TEST(vec2_addition_flottante) {
    ani::Vec2 a{0.1f, 0.2f};
    ani::Vec2 b{0.2f, 0.4f};
    ani::Vec2 res = ani::additionner(a, b);

    ASSERT_NEAR(0.3f, res.x, 1e-5f);
    ASSERT_NEAR(0.6f, res.y, 1e-5f);
}
