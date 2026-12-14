#include <iostream>
#include <cmath>
#include <iomanip>

using Fonction = double (*)(double);

double integrale(Fonction f, double a, double b) {
    double pas = (b - a) / 1000;
    double somme = 0.0;
    for (int i = 0; i < 1000; i++) {
        somme += f(a + i * pas) * pas;
    }
    return somme;
}

double derivee(Fonction f, double x) {
    double h = 1e-6;
    return (f(x + h) - f(x - h)) / (2 * h);
}

// Dichotomie : f(a) et f(b) sont de signes contraires.
// Arrêt : au plus 100 tours, ou dès que l'intervalle est plus petit que 1e-12.
double zero(Fonction f, double a, double b) {
    for (int i = 0; i < 100 && (b - a) > 1e-12; i++) {
        double m = (a + b) / 2;
        if (f(a) * f(m) <= 0) {
            b = m;
        } else {
            a = m;
        }
    }
    return (a + b) / 2;
}

double carre(double x) { return x * x; }
double carre_moins_deux(double x) { return x * x - 2; }

int main() {
    std::cout << std::setprecision(10);
    std::cout << "Integrale sin [0,3.14159] : " << integrale(sin, 0, 3.14159) << "\n";
    std::cout << "Integrale carre [0,1] : " << integrale(carre, 0, 1) << "\n";
    std::cout << "Derivee sin en 0 : " << derivee(sin, 0) << "\n";
    double z = zero(carre_moins_deux, 1, 2);
    std::cout << "Zero de x*x-2 : " << z << "\n";
    std::cout << "sqrt(2) : " << std::sqrt(2.0) << "\n";
    std::cout << std::scientific << "Ecart : " << std::fabs(z - std::sqrt(2.0)) << "\n";
    return 0;
}