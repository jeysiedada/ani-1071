#include <iostream>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    bool precedent = false;
    int appuis = 0;
    int relaches = 0;

    for (int i = 1; i <= n; ++i) {
        int etat_lu = 0;
        std::cin >> etat_lu;
        bool actuel = (etat_lu == 1);

        if (actuel && !precedent) {
            std::cout << i << " APPUYE\n";
            ++appuis;
        } else if (actuel && precedent) {
            std::cout << i << " MAINTENU\n";
        } else if (!actuel && precedent) {
            std::cout << i << " RELACHE\n";
            ++relaches;
        } else {
            std::cout << i << " RIEN\n";
        }

        precedent = actuel;
    }

    std::cout << "APPUIS " << appuis << "\n";
    std::cout << "RELACHES " << relaches << "\n";

    return 0;
}
