#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

// Compilation : clang++ -std=c++17 -O2 -Wall grille.cpp -o grille
// Exécution   : ./grille > mesures.txt

struct Disque {
    double x;
    double y;
};

using Paires = std::vector<std::pair<int, int>>;

struct Resultat {
    Paires collisions;
    long long tests = 0;
};

const double RAYON = 5.0;
const double CASE_CHOISIE = 10.0;

static bool seTouchent(const Disque& a, const Disque& b) {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return dx * dx + dy * dy <= 4.0 * RAYON * RAYON;
}

static Resultat naif(const std::vector<Disque>& disques) {
    Resultat r;
    const int n = static_cast<int>(disques.size());
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            ++r.tests;
            if (seTouchent(disques[i], disques[j])) {
                r.collisions.push_back({i, j});
            }
        }
    }
    return r;
}

// La case doit mesurer au moins un diamètre, sinon les 8 voisines ne suffisent pas.
static Resultat grille(const std::vector<Disque>& disques, double monde, double cote) {
    Resultat r;
    const int n = static_cast<int>(disques.size());
    const int cases = static_cast<int>(monde / cote) + 1;
    std::vector<std::vector<int>> contenu(cases * cases);
    for (int i = 0; i < n; ++i) {
        const int colonne = static_cast<int>(disques[i].x / cote);
        const int ligne = static_cast<int>(disques[i].y / cote);
        contenu[ligne * cases + colonne].push_back(i);
    }
    for (int i = 0; i < n; ++i) {
        const int colonne = static_cast<int>(disques[i].x / cote);
        const int ligne = static_cast<int>(disques[i].y / cote);
        // La case du disque et les huit voisines
        for (int dl = -1; dl <= 1; ++dl) {
            for (int dc = -1; dc <= 1; ++dc) {
                const int c = colonne + dc;
                const int l = ligne + dl;
                if (c < 0 || l < 0 || c >= cases || l >= cases) {
                    continue;
                }
                for (int j : contenu[l * cases + c]) {
                    if (j <= i) {
                        continue;  // chaque paire une seule fois
                    }
                    ++r.tests;
                    if (seTouchent(disques[i], disques[j])) {
                        r.collisions.push_back({i, j});
                    }
                }
            }
        }
    }
    return r;
}

// Densité constante : 1000 disques dans un monde de 1000 x 1000
static double coteMonde(int n) {
    return std::sqrt(n * 1000.0);
}

static std::vector<Disque> creer(int n) {
    std::mt19937 generateur(12345);
    const double monde = coteMonde(n);
    std::vector<Disque> disques(n);
    for (Disque& d : disques) {
        d.x = generateur() / 4294967296.0 * monde;
        d.y = generateur() / 4294967296.0 * monde;
    }
    return disques;
}

// Temps médian sur 101 essais, en microsecondes
template <typename Fonction>
static double chronometrer(Fonction fonction) {
    std::vector<double> temps;
    for (int essai = 0; essai < 101; ++essai) {
        const auto debut = std::chrono::steady_clock::now();
        const Resultat r = fonction();
        const auto fin = std::chrono::steady_clock::now();
        volatile std::size_t garde = r.collisions.size();
        (void)garde;
        temps.push_back(std::chrono::duration<double, std::micro>(fin - debut).count());
    }
    std::sort(temps.begin(), temps.end());
    return temps[temps.size() / 2];
}

int main() {
    for (int n : {100, 200, 400, 800, 1000, 1600}) {
        const std::vector<Disque> disques = creer(n);
        const double monde = coteMonde(n);
        Resultat a = naif(disques);
        Resultat b = grille(disques, monde, CASE_CHOISIE);
        std::sort(a.collisions.begin(), a.collisions.end());
        std::sort(b.collisions.begin(), b.collisions.end());
        if (a.collisions != b.collisions) {
            std::cerr << "ERREUR : collisions differentes pour " << n << '\n';
            return 1;
        }
        std::cerr << "verification " << n << " : " << a.collisions.size()
                  << " collisions identiques\n";
        if (n == 1000) {
            continue;  // 1000 : vérification seulement
        }
        const double usNaif = chronometrer([&] { return naif(disques); });
        const double usGrille =
            chronometrer([&] { return grille(disques, monde, CASE_CHOISIE); });
        std::cout << "disques : " << n << ", naif tests : " << a.tests
                  << ", grille tests : " << b.tests << ", naif us : " << std::llround(usNaif)
                  << ", grille us : " << std::llround(usGrille) << '\n';
    }

    // Essai de plusieurs tailles de case
    const std::vector<Disque> disques = creer(1600);
    for (double cote : {10.0, 20.0, 40.0, 80.0, 160.0}) {
        const Resultat r = grille(disques, coteMonde(1600), cote);
        std::cerr << "case " << cote << " : " << r.tests << " tests, "
                  << chronometrer([&] { return grille(disques, coteMonde(1600), cote); })
                  << " us\n";
    }
    return 0;
}
