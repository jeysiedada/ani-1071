#include <NKLogger/NkLog.h>
#include <NKWindow/NkWindow.h>
#include <NKWindow/NkEvent.h>

int main() {
    nkentseu::NkLog::Initialize("Ani1071");

    nkentseu::NkWindow window;
    if (!window.Create("Ani1071 - Fenetre", 800, 600)) {
        logger.Error("Impossible de creer la fenetre");
        nkentseu::NkLog::Shutdown();
        return 1;
    }

    logger.Info("Fenetre ouverte ({0}x{1})", 800, 600);

    int demandes_fermeture = 0;

    while (window.IsOpen()) {
        nkentseu::NkEvent event;
        while (window.PollEvent(event)) {
            if (event.type == nkentseu::NkEventType::WindowClose) {
                ++demandes_fermeture;
                logger.Info("Evenement recu : demande de fermeture #{0}", demandes_fermeture);

                if (demandes_fermeture == 1) {
                    logger.Info("fermeture refusee");
                } else {
                    logger.Info("fermeture acceptee");
                    window.Close();
                }
            } else if (event.type == nkentseu::NkEventType::KeyPressed) {
                logger.Info("Evenement recu : touche enfoncee (code {0})", event.key.code);
            } else if (event.type == nkentseu::NkEventType::MouseButtonPressed) {
                logger.Info("Evenement recu : clic souris ({0}, {1})", event.mouse.x, event.mouse.y);
            } else if (event.type == nkentseu::NkEventType::WindowResized) {
                logger.Info("Evenement recu : redimensionnement ({0}x{1})", event.size.width, event.size.height);
            }
        }
    }

    logger.Info("Sortie propre de la boucle principale");
    nkentseu::NkLog::Shutdown();
    return 0;
}
