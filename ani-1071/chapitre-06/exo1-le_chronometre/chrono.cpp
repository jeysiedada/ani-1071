#include <chrono>
#include <cstdio>

// Rend le nombre de secondes ecoulees depuis un instant quelconque.
double maintenant()
{
    using namespace std::chrono;
    auto t = steady_clock::now().time_since_epoch();
    return duration<double>(t).count(); // en secondes
}

int main()
{
    // 1) La boucle seule : on additionne les entiers de 1 a un million.
    // total est un long long car la somme depasse deux milliards.
    long long total = 0;

    double debut = maintenant();
    for (int i = 1; i <= 1000000; i++) {
        total += i;
    }
    double fin = maintenant();
    double dureeBoucle = fin - debut;

    printf("total = %lld\n", total);
    printf("duree de la boucle = %.9f s\n", dureeBoucle);

    // 2) Un printf seul : 5 mesures de suite.
    // On garde les durees dans un tableau et on les affiche seulement apres,
    // sinon l'affichage fausserait les mesures suivantes.
    double durees[5];
    for (int k = 0; k < 5; k++) {
        double d = maintenant();
        printf("ligne courte\n");
        double f = maintenant();
        durees[k] = f - d;
    }

    for (int k = 0; k < 5; k++) {
        printf("printf essai %d = %.9f s\n", k + 1, durees[k]);
    }

    return 0;
}