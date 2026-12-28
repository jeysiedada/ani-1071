#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

// Jeu : une bille rebondit entre des bumpers ronds ; le joueur déplace celui du bas.
// Aucune heure courante ; le hasard vient d'un générateur à graine fixe.

const double LARGEUR = 400.0;
const double HAUTEUR = 300.0;
const double RAYON = 6.0;
const int NB_PAS = 6000;
const int PAS_PERTURBE = 40;
const int PAS_CAPTURE = 300;

struct Etat {
    double x = 57.0;
    double y = 43.0;
    double vx = 2.3;
    double vy = 1.7;
    double raquette = 200.0;
};

struct Cercle {
    double x;
    double y;
    double r;
};

const Cercle BUMPERS[] = {{100, 90, 28}, {300, 90, 28}, {200, 150, 32},
                          {90, 210, 24}, {310, 210, 24}, {200, 40, 18}};

static void rebondirSur(Etat& e, const Cercle& c) {
    const double dx = e.x - c.x;
    const double dy = e.y - c.y;
    const double d = std::sqrt(dx * dx + dy * dy);
    const double contact = c.r + RAYON;
    if (d >= contact || d == 0.0) {
        return;
    }
    const double nx = dx / d;
    const double ny = dy / d;
    const double approche = e.vx * nx + e.vy * ny;
    if (approche < 0.0) {
        e.vx -= 2.0 * approche * nx;
        e.vy -= 2.0 * approche * ny;
    }
    e.x = c.x + nx * contact;
    e.y = c.y + ny * contact;
}

// entree : -1 (gauche), 0 (rien), 1 (droite)
static void avancer(Etat& e, int entree) {
    e.raquette += 4.0 * entree;
    if (e.raquette < 30.0) e.raquette = 30.0;
    if (e.raquette > LARGEUR - 30.0) e.raquette = LARGEUR - 30.0;
    e.x += e.vx;
    e.y += e.vy;
    if (e.x < RAYON) { e.x = RAYON; e.vx = std::fabs(e.vx); }
    if (e.x > LARGEUR - RAYON) { e.x = LARGEUR - RAYON; e.vx = -std::fabs(e.vx); }
    if (e.y < RAYON) { e.y = RAYON; e.vy = std::fabs(e.vy); }
    if (e.y > HAUTEUR - RAYON) { e.y = HAUTEUR - RAYON; e.vy = -std::fabs(e.vy); }
    for (const Cercle& c : BUMPERS) {
        rebondirSur(e, c);
    }
    rebondirSur(e, {e.raquette, HAUTEUR - 30.0, 22.0});
}

static bool identiques(const Etat& a, const Etat& b) {
    return std::memcmp(&a, &b, sizeof(Etat)) == 0;
}

// Nombre de flottants représentables entre a et b (même signe)
static long long ulps(double a, double b) {
    std::int64_t ia = 0;
    std::int64_t ib = 0;
    std::memcpy(&ia, &a, sizeof a);
    std::memcpy(&ib, &b, sizeof b);
    return std::llabs(static_cast<long long>(ia - ib));
}

static void capturer(const Etat& e) {
    std::ofstream image("avant.ppm", std::ios::binary);
    image << "P6\n" << 400 << ' ' << 300 << "\n255\n";
    auto dans = [](int px, int py, double x, double y, double r) {
        return (px - x) * (px - x) + (py - y) * (py - y) <= r * r;
    };
    for (int py = 0; py < 300; ++py) {
        for (int px = 0; px < 400; ++px) {
            unsigned char c[3] = {20, 24, 40};
            for (const Cercle& b : BUMPERS) {
                if (dans(px, py, b.x, b.y, b.r)) { c[0] = 80; c[1] = 130; c[2] = 220; }
            }
            if (dans(px, py, e.raquette, HAUTEUR - 30.0, 22.0)) { c[0] = 90; c[1] = 200; c[2] = 110; }
            if (dans(px, py, e.x, e.y, RAYON)) { c[0] = 255; c[1] = 190; c[2] = 40; }
            image.write(reinterpret_cast<char*>(c), 3);
        }
    }
}

int main() {
    // 1. Partie originale : on enregistre seulement les entrées
    {
        std::ofstream enregistrement("entrees.rec");
        std::mt19937 joueur(2026);
        int entree = 0;
        for (int pas = 1; pas <= NB_PAS; ++pas) {
            if (pas % 20 == 1) {
                entree = static_cast<int>(joueur() % 3) - 1;
            }
            enregistrement << entree << '\n';
        }
    }
    std::vector<int> entrees;
    std::ifstream lecture("entrees.rec");
    for (int entree = 0; lecture >> entree;) {
        entrees.push_back(entree);
    }
    std::vector<Etat> original;
    Etat e;
    for (int entree : entrees) {
        avancer(e, entree);
        original.push_back(e);
    }

    // 2. Rejeu depuis le même état de départ, comparaison à chaque pas
    std::ofstream journal("journal.txt");
    Etat r;
    for (std::size_t i = 0; i < entrees.size(); ++i) {
        avancer(r, entrees[i]);
        if (!identiques(original[i], r)) {
            std::cerr << "Rejeu different au pas " << i + 1 << '\n';
            return 1;
        }
        if (i < 60) {
            const long long a = std::llround(original[i].x * 1000);
            const long long b = std::llround(r.x * 1000);
            journal << "pas : " << i + 1 << ", original : " << a << ", rejeu : " << b
                    << ", ecart : " << std::llabs(a - b) << '\n';
        }
        if (i + 1 == PAS_CAPTURE) {
            capturer(r);
        }
    }

    // 3. Rejeu perturbé : x avance d'un seul flottant (1 ulp) au pas 40
    Etat p;
    int premier = 0;
    int visible = 0;
    long long ecartPremier = 0;
    for (std::size_t i = 0; i < entrees.size(); ++i) {
        const int pas = static_cast<int>(i) + 1;
        avancer(p, entrees[i]);
        if (pas == PAS_PERTURBE) {
            p.x = std::nextafter(p.x, LARGEUR);
        }
        if (premier == 0 && !identiques(original[i], p)) {
            premier = pas;
            ecartPremier = ulps(original[i].x, p.x);
        }
        const double dx = original[i].x - p.x;
        const double dy = original[i].y - p.y;
        if (visible == 0 && std::sqrt(dx * dx + dy * dy) >= 1.0) {
            visible = pas;
        }
    }
    std::ofstream divergence("divergence.txt");
    divergence << "premier pas divergent : " << premier << ", pas ou ca se voit : " << visible
               << ", ecart au premier : " << ecartPremier << '\n';
    std::cout << "rejeu identique sur " << entrees.size() << " pas\n";
    return 0;
}
