#include <NKLogger/NkLog.h>
#include <NKWindow/NkWindow.h>
#include <NKWindow/NkEvent.h>
#include <chrono>
#include <cmath>
#include <fstream>
#include <thread>

struct Balle {
    double y = 50.0;
    double vy = 0.0;
};

int main() {
    nkentseu::NkLog::Initialize("Ani1071");

    nkentseu::NkWindow window;
    if (!window.Create("Ani1071 - Pas fixe complet", 800, 600)) {
        nkentseu::NkLog::Shutdown();
        return 1;
    }

    const double pas = 1.0 / 120.0;   // 120 pas physiques par seconde
    const double plafond = 0.25;      // Plafond d'un quart de seconde
    const double gravite = 980.0;     // Pixels/s^2
    const double sol_y = 550.0;

    Balle actuelle;
    Balle precedente = actuelle;

    double accumulateur = 0.0;
    auto temps_precedent = std::chrono::steady_clock::now();

    std::ofstream fichier_mesures("mesures.txt");
    int tour = 0;

    while (window.IsOpen()) {
        ++tour;

        // Provocation volontaire d'un a-coup d'une seconde au 10e tour
        if (tour == 10) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        auto maintenant = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(maintenant - temps_precedent).count();
        temps_precedent = maintenant;

        // 1. Plafond : remplace dt s'il depasse 0.25 s
        if (dt > plafond) {
            dt = plafond;
        }

        // 2. Seau : accumule le temps sans jamais remettre a zero entre deux images
        accumulateur += dt;

        nkentseu::NkEvent event;
        while (window.PollEvent(event)) {
            if (event.type == nkentseu::NkEventType::WindowClose) {
                window.Close();
            }
        }

        int pas_faits = 0;
        while (accumulateur >= pas) {
            precedente = actuelle;

            // Mise a jour physique deterministe a pas fixe
            actuelle.vy += gravite * pas;
            actuelle.y += actuelle.vy * pas;

            if (actuelle.y > sol_y) {
                actuelle.y = sol_y;
                actuelle.vy = -actuelle.vy * 0.85;
            }

            accumulateur -= pas;
            ++pas_faits;
        }

        // 3. Interpolation : calculee uniquement pour l'affichage (jamais rangee dans l'etat)
        double alpha = accumulateur / pas;
        double y_affichee = precedente.y * (1.0 - alpha) + actuelle.y * alpha;
        (void)y_affichee; // Utiliser y_affichee pour dessiner la balle a l'ecran

        if (tour <= 10) {
            int alpha_milliemes = static_cast<int>(std::lround(alpha * 1000.0));
            fichier_mesures << "image " << tour
                            << ", alpha en milliemes : " << alpha_milliemes
                            << ", pas faits : " << pas_faits << "\n";
        }
    }

    fichier_mesures.close();
    nkentseu::NkLog::Shutdown();
    return 0;
}
