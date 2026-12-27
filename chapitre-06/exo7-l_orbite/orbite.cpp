#include <cmath>
#include <cstdio>

struct Vec2
{
    double x;
    double y;
};

const double MU = 100.0;

// ---- Image de caracteres (celle de l'enonce) ----
const int H = 20, L = 40;
char image[H][L];

void effacer(char c = ' ')
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < L; x++)
            image[y][x] = c;
}

void point(int x, int y, char c = '@')
{
    if (x < 0 || x >= L || y < 0 || y >= H) return;   // hors de la grille : rien
    image[y][x] = c;
}

void afficher()
{
    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < L; x++) printf("%c", image[y][x]);
        printf("\n");
    }
}

// ---- Physique ----

double longueur(Vec2 a)
{
    return std::sqrt(a.x * a.x + a.y * a.y);
}

// Acceleration de la gravite : a = -mu * p / |p|^3
Vec2 acceleration(Vec2 p)
{
    double r = longueur(p);
    double k = -MU / (r * r * r);
    return {k * p.x, k * p.y};
}

// Euler explicite : la position avance avec l'ANCIENNE vitesse, puis la vitesse est mise a jour.
void eulerExplicite(Vec2& p, Vec2& v, Vec2 a, double dt)
{
    p.x = p.x + v.x * dt;
    p.y = p.y + v.y * dt;
    v.x = v.x + a.x * dt;
    v.y = v.y + a.y * dt;
}

// Euler semi-implicite : la vitesse d'abord, puis la position avec la NOUVELLE vitesse.
void eulerSemiImplicite(Vec2& p, Vec2& v, Vec2 a, double dt)
{
    v.x = v.x + a.x * dt;
    v.y = v.y + a.y * dt;
    p.x = p.x + v.x * dt;
    p.y = p.y + v.y * dt;
}

// Place un point de l'orbite dans l'image.
// Echelle : 0.14 case par unite en x et 0.07 en y (un caractere est environ deux fois plus haut que large).
// L'orbite explicite monte jusqu'a un rayon d'environ 135 : 135 * 0.14 = 18.9 < 20 et 135 * 0.07 = 9.5 < 10, elle tient.
// La ligne 0 est en haut, donc y grandit vers le bas : une orbite retournee n'est pas une faute.
void tracer(Vec2 p, char c)
{
    int x = (int)std::lround(L / 2 + p.x * 0.14);
    int y = (int)std::lround(H / 2 + p.y * 0.07);
    point(x, y, c);
}

// Simule 'nbPas' pas avec les deux methodes (chacune avec SA planete).
void simuler(double dt, int nbPas, bool dessiner)
{
    // chaque methode a sa propre position et sa propre vitesse
    Vec2 pE = {100, 0}, vE = {0, 1};
    Vec2 pS = {100, 0}, vS = {0, 1};

    if (dessiner) {
        effacer();
        tracer(pE, 'E');
        tracer(pS, 'S');
    }

    for (int i = 1; i <= nbPas; i++) {
        eulerExplicite(pE, vE, acceleration(pE), dt);
        eulerSemiImplicite(pS, vS, acceleration(pS), dt);

        if (dessiner) {
            tracer(pE, 'E');
            tracer(pS, 'S');
        }

        // Releve tous les 500 pas
        if (i % 500 == 0) {
            printf("%d %.6f %.6f\n", i, longueur(pE), longueur(pS));
        }
    }
}

int main()
{
    // Pas choisi : 10000 pas de 0.5 s = 5000 s ; la periode vaut 2 * pi * 100 = 628.3 s, soit environ 8 tours.
    double dt = 0.5;
    printf("dt = %g, duree d'un tour = %.2f s, duree simulee = %g s (%.2f tours)\n",
           dt, 2 * 3.14159265358979323846 * 100.0, dt * 10000, dt * 10000 / (2 * 3.14159265358979323846 * 100.0));

    printf("--- pas %g : pas, distance explicite, distance semi-implicite\n", dt);
    simuler(dt, 10000, true);

    printf("--- dessin\n");
    afficher();

    printf("--- pas %g\n", dt / 10);
    simuler(dt / 10, 10000, false);

    return 0;
}