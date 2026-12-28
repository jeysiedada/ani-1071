#include <NKLogger/NkLog.h>
#include <NKWindow/NkWindow.h>
#include <NKWindow/NkEvent.h>
#include <chrono>
#include <cmath>
#include <fstream>

enum class ModePilotage {
    ParEvenement = 1,
    ParEtat = 2,
    ParAxe = 3
};

int main() {
    nkentseu::NkLog::Initialize("Ani1071");

    nkentseu::NkWindow window;
    if (!window.Create("Ani1071 - Les trois hauteurs", 800, 600)) {
        nkentseu::NkLog::Shutdown();
        return 1;
    }

    ModePilotage mode = ModePilotage::ParEvenement;
    float carre_x = 50.0f;
    float position_depart_mesure = 50.0f;

    bool fleche_droite_tenue = false;
    bool fleche_gauche_tenue = false;

    bool mesure_en_cours = false;
    double temps_mesure = 0.0;

    int dist_evenement = 0;
    int dist_etat = 0;
    int dist_axe = 0;

    const double dt_fixe = 1.0 / 60.0; // 60 pas par seconde
    double accumulateur = 0.0;
    auto temps_precedent = std::chrono::steady_clock::now();

    while (window.IsOpen()) {
        auto maintenant = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(maintenant - temps_precedent).count();
        temps_precedent = maintenant;
        if (dt > 0.25) {
            dt = 0.25;
        }
        accumulateur += dt;

        // 1. Vidage de la file d'evenements
        nkentseu::NkEvent event;
        while (window.PollEvent(event)) {
            if (event.type == nkentseu::NkEventType::WindowClose) {
                window.Close();
            } else if (event.type == nkentseu::NkEventType::KeyPressed) {
                // Bascule de mode avec 1, 2 ou 3
                if (event.key.code == nkentseu::NkKey::Num1) {
                    mode = ModePilotage::ParEvenement;
                    carre_x = 50.0f;
                    mesure_en_cours = false;
                } else if (event.key.code == nkentseu::NkKey::Num2) {
                    mode = ModePilotage::ParEtat;
                    carre_x = 50.0f;
                    mesure_en_cours = false;
                } else if (event.key.code == nkentseu::NkKey::Num3) {
                    mode = ModePilotage::ParAxe;
                    carre_x = 50.0f;
                    mesure_en_cours = false;
                }

                // Suivi de l'etat des fleches
                if (event.key.code == nkentseu::NkKey::Right) {
                    if (!fleche_droite_tenue) {
                        fleche_droite_tenue = true;
                        position_depart_mesure = carre_x;
                        temps_mesure = 0.0;
                        mesure_en_cours = true;
                    }
                    // Mode 1 : deplacement declenche directement par chaque evenement KeyPressed
                    if (mode == ModePilotage::ParEvenement) {
                        carre_x += 4.0f;
                    }
                } else if (event.key.code == nkentseu::NkKey::Left) {
                    fleche_gauche_tenue = true;
                }
            } else if (event.type == nkentseu::NkEventType::KeyReleased) {
                if (event.key.code == nkentseu::NkKey::Right) {
                    fleche_droite_tenue = false;
                    mesure_en_cours = false;
                } else if (event.key.code == nkentseu::NkKey::Left) {
                    fleche_gauche_tenue = false;
                }
            }
        }

        // 2. Mise a jour physique a pas fixe
        while (accumulateur >= dt_fixe) {
            accumulateur -= dt_fixe;

            if (mode == ModePilotage::ParEtat) {
                if (fleche_droite_tenue) {
                    carre_x += static_cast<float>(120.0 * dt_fixe); // 120 px/s
                }
            } else if (mode == ModePilotage::ParAxe) {
                int axe = (fleche_droite_tenue ? 1 : 0) - (fleche_gauche_tenue ? 1 : 0);
                carre_x += static_cast<float>(axe * 120.0 * dt_fixe); // 120 px/s
            }

            if (mesure_en_cours) {
                temps_mesure += dt_fixe;
                if (temps_mesure >= 3.0) {
                    int distance = static_cast<int>(std::lround(carre_x - position_depart_mesure));
                    if (mode == ModePilotage::ParEvenement) {
                        dist_evenement = distance;
                    } else if (mode == ModePilotage::ParEtat) {
                        dist_etat = distance;
                    } else if (mode == ModePilotage::ParAxe) {
                        dist_axe = distance;
                    }
                    mesure_en_cours = false;
                    logger.Info("Mesure 3s mode {0} : {1} pixels", static_cast<int>(mode), distance);
                }
            }
        }
    }

    std::ofstream fichier_mesures("mesures.txt");
    fichier_mesures << "par evenement, 3 secondes : " << dist_evenement << " pixels\n";
    fichier_mesures << "par etat, 3 secondes : " << dist_etat << " pixels\n";
    fichier_mesures << "par axe, 3 secondes : " << dist_axe << " pixels\n";
    fichier_mesures.close();

    nkentseu::NkLog::Shutdown();
    return 0;
}
