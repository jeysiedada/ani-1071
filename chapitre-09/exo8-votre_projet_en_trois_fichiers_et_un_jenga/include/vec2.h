#pragma once

namespace ani {

struct Vec2 {
    float x;
    float y;
};

Vec2 additionner(Vec2 a, Vec2 b);
Vec2 multiplier(Vec2 v, float scalaire);
float norme_carree(Vec2 v);

} // namespace ani
