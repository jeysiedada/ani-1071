#include <vec2.h>

namespace {

float carre(float valeur) {
    return valeur * valeur;
}

} // namespace

namespace ani {

Vec2 additionner(Vec2 a, Vec2 b) {
    return {a.x + b.x, a.y + b.y};
}

Vec2 multiplier(Vec2 v, float scalaire) {
    return {v.x * scalaire, v.y * scalaire};
}

float norme_carree(Vec2 v) {
    return carre(v.x) + carre(v.y);
}

} // namespace ani
