
#include <iostream>
#include <cmath>
#include <iomanip>
#include <limits>

using namespace std;

// Pointeur vers une fonction prenant un double et retournant un double
using Fonction = double (*)(double);

// Fonctions de test
double sinus(double x) {
    return sin(x);
}

double carre(double x) {
    return x * x;
}

double racineDeux(double x) {
    return x * x - 2;
}

// Calcul de l'integrale par la methode des rectangles
double integrale(Fonction f, double a, double b) {
    double pas = (b - a) / 1000.0;
    double somme = 0.0;

    for (int i = 0; i < 1000; i++) {
        somme += f(a + i * pas) * pas;
    }

    return somme;
}

// Calcul de la derivee par difference centree
double derivee(Fonction f, double x) {
    double h = 1e-6;

    return (f(x + h) - f(x - h)) / (2 * h);
}

// Recherche d'un zero par dichotomie
double zero(Fonction f, double a, double b) {
    double fa = f(a);
    double fb = f(b);

    if (fa == 0) return a;
    if (fb == 0) return b;

    if ((fa < 0 && fb < 0) || (fa > 0 && fb > 0)) {
        return numeric_limits<double>::quiet_NaN();
    }

    int iterations = 0;

    while ((b - a) > 1e-12 && iterations < 200) {
        double milieu = (a + b) / 2.0;
        double fm = f(milieu);

        if (fm == 0) {
            return milieu;
        }

        if ((fa < 0 && fm > 0) || (fa > 0 && fm < 0)) {
            b = milieu;
            fb = fm;
        } else {
            a = milieu;
            fa = fm;
        }

        iterations++;
    }

    return (a + b) / 2.0;
}

int main() {
    cout << fixed << setprecision(12);

    // Verification de l'integrale
    double resultatSin = integrale(sinus, 0, 3.14159);
    double resultatCarre = integrale(carre, 0, 1);

    // Verification de la derivee
    double resultatDerivee = derivee(sinus, 0);

    // Verification du zero
    double resultatZero = zero(racineDeux, 1, 2);
    double ecart = fabs(resultatZero - sqrt(2.0));

    cout << "Integrale de sin : " << resultatSin << endl;
    cout << "Integrale de x*x : " << resultatCarre << endl;
    cout << "Derivee de sin en 0 : " << resultatDerivee << endl;
    cout << "Zero de x*x - 2 : " << resultatZero << endl;
    cout << "Ecart avec sqrt(2) : " << ecart << endl;

    return 0;
}
