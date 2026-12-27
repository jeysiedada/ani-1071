#include <chrono>
#include <cstdio>
#include <cstdlib>

// Rend le nombre de secondes ecoulees depuis un instant quelconque.
double maintenant()
{
    using namespace std::chrono;
    auto t = steady_clock::now().time_since_epoch();
    return duration<double>(t).count(); // en secondes
}

const double PAS = 1.0 / 120.0; // 120 pas par seconde

// Variable globale : compte les appels a mettreAJour.
long long nbAppels = 0;

// Ne fait que compter ses appels.
void mettreAJour(double dt)
{
    (void)dt; // dt n'est pas utilise ici
    nbAppels++;
}

// Remplace dessiner() : une boucle qui ne fait rien pendant 'duree' secondes.
// Elle relit la montre a chaque tour, donc le compilateur ne peut pas la supprimer.
void attendre(double duree)
{
    double fin = maintenant() + duree;
    while (maintenant() < fin) {
        // ne rien faire
    }
}

// Duree tiree au hasard par rand(), entre mini et maxi (en secondes).
double dureeAuHasard(double mini, double maxi)
{
    double r = (double)rand() / RAND_MAX; // entre 0 et 1
    return mini + r * (maxi - mini);
}

// Fait tourner la grande boucle a pas fixe pendant 10 secondes.
void essai(const char* nom, double attenteMini, double attenteMaxi)
{
    nbAppels = 0;
    long long nbTours = 0;
    double attenteMax = 0;

    double accumulateur = 0.0;
    double debut = maintenant();
    double precedent = debut;

    // On arrete la boucle sur la montre : 10 secondes depuis le debut.
    while (maintenant() - debut < 10.0) {
        double actuel = maintenant();
        accumulateur += actuel - precedent;
        precedent = actuel;

        while (accumulateur >= PAS) {
            mettreAJour(PAS); // toujours le meme dt
            accumulateur -= PAS;
        }

        // A la place de dessiner() : attente de duree variable
        double duree = dureeAuHasard(attenteMini, attenteMaxi);
        if (duree > attenteMax) {
            attenteMax = duree;
        }
        attendre(duree);

        nbTours++;
    }

    printf("%s\n", nom);
    printf("  duree maximale d'une attente = %.6f s (%.2f PAS)\n", attenteMax, attenteMax / PAS);
    printf("  nombre de tours = %lld\n", nbTours);
    printf("  nombre d'appels a mettreAJour = %lld\n", nbAppels);
}

int main()
{
    srand(12345);

    // Appels attendus : 10 secondes * 120 pas par seconde = 1200
    printf("Appels attendus : %.0f\n", 10.0 / PAS);

    // Essai 1 : attentes courtes, entre 0 et 1 ms (bien plus courtes qu'un PAS = 8.33 ms)
    essai("Attentes courtes", 0.0, 0.001);

    // Essai 2 : attentes longues, de 2 a 5 PAS
    essai("Attentes longues", 2 * PAS, 5 * PAS);

    return 0;
}