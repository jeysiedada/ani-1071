#include <cmath>
#include <cstdio>

using Fonction = double (*)(double);

double carre(double x) {
    return x * x;
}

double fonctionRacine2(double x) {
    return x * x - 2.0;
}

double integrale(Fonction f, double a, double b) {
    const int nbPas = 1000;
    double pas = (b - a) / nbPas;
    double somme = 0.0;
    for (int i = 0; i < nbPas; ++i) {
        somme += f(a + i * pas) * pas;
    }
    return somme;
}

double derivee(Fonction f, double x) {
    const double h = 1e-6;
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

double zero(Fonction f, double a, double b) {
    const double tolerance = 1e-12;
    const int maxIterations = 200;
    double gauche = a;
    double droite = b;
    double fg = f(gauche);

    for (int iter = 0; iter < maxIterations && (droite - gauche) > tolerance; ++iter) {
        double milieu = 0.5 * (gauche + droite);
        double fm = f(milieu);
        if (fm == 0.0) {
            return milieu;
        }
        if ((fg < 0.0 && fm > 0.0) || (fg > 0.0 && fm < 0.0)) {
            droite = milieu;
        } else {
            gauche = milieu;
            fg = fm;
        }
    }
    return 0.5 * (gauche + droite);
}

int main() {
    double aireSin = integrale(std::sin, 0.0, 3.14159);
    double aireCarre = integrale(carre, 0.0, 1.0);
    double derivSin0 = derivee(std::sin, 0.0);
    double racine2Calc = zero(fonctionRacine2, 1.0, 2.0);
    double racine2Ref = std::sqrt(2.0);
    double ecartRacine2 = std::fabs(racine2Calc - racine2Ref);

    printf("Integrale sin [0, 3.14159] : %.10f\n", aireSin);
    printf("Integrale carre [0, 1] : %.10f\n", aireCarre);
    printf("Derivee sin en 0 (h=1e-6) : %.10f\n", derivSin0);
    printf("Zero (x*x - 2) sur [1, 2] : %.12f | sqrt(2) : %.12f | ecart : %.3e\n",
           racine2Calc, racine2Ref, ecartRacine2);

    return 0;
}