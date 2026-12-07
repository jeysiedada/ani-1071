#include <cstdio>

// Compiler avec -DAVEC_TABLEAU pour ajouter le grand tableau local.
long long descendre(long long profondeur) {
    std::printf("%lld\n", profondeur);
    std::fflush(stdout);
#ifdef AVEC_TABLEAU
    int gros[1000];
    gros[profondeur % 1000] = static_cast<int>(profondeur);
    return descendre(profondeur + 1) + gros[profondeur % 1000];
#else
    return descendre(profondeur + 1) + 1;
#endif
}

int main() {
    descendre(1);
    return 0;
}