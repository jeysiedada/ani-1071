#include <NKLogger/NkLog.h>
#include <cstdio>
#include <vector>

int main() {
    nkentseu::NkLog::Initialize("Ani1071");

    logger.Info("Demarrage du calcul des scores pour {0} joueurs", 4);
    logger.Debug("Verification interne du tampon memoire avant boucle");

    std::vector<int> scores = {120, -5, 340, 210};
    int total = 0;
    int valides = 0;

    for (std::size_t i = 0; i < scores.size(); ++i) {
        if (scores[i] < 0) {
            logger.Warn("Score negatif ignore pour le joueur {0} : {1}", i + 1, scores[i]);
            continue;
        }
        total += scores[i];
        ++valides;
        logger.Info("Joueur {0} valide avec {1} points", i + 1, scores[i]);
    }

    if (valides == 0) {
        logger.Error("Aucun score valide trouve sur {0} entrees", scores.size());
    }

    // Conservation des printf pour la sortie utile (le resultat du programme)
    std::printf("JOUEURS VALIDES : %d\n", valides);
    std::printf("SCORE TOTAL : %d\n", total);
    std::printf("MOYENNE : %.2f\n", valides > 0 ? static_cast<double>(total) / valides : 0.0);

    nkentseu::NkLog::Shutdown();
    return 0;
}
