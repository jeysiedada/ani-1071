#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int reussis = 0;
    int echoues = 0;

    for (int i = 1; i <= n; ++i) {
        std::string type;
        int attendu = 0;
        int obtenu = 0;
        std::cin >> type >> attendu >> obtenu;

        bool ok = false;
        if (type == "EQUAL") {
            ok = (attendu == obtenu);
        } else if (type == "NOT_EQUAL") {
            ok = (attendu != obtenu);
        } else if (type == "LESS") {
            ok = (attendu < obtenu);
        } else if (type == "GREATER") {
            ok = (attendu > obtenu);
        } else if (type == "LESS_EQUAL") {
            ok = (attendu <= obtenu);
        } else if (type == "GREATER_EQUAL") {
            ok = (attendu >= obtenu);
        }

        if (ok) {
            std::cout << "cas " << i << " OK\n";
            ++reussis;
        } else {
            std::cout << "cas " << i << " ECHEC attendu " << attendu << " obtenu " << obtenu << "\n";
            ++echoues;
        }
    }

    std::cout << "REUSSIS " << reussis << "\n";
    std::cout << "ECHOUES " << echoues << "\n";

    if (echoues == 0) {
        std::cout << "VERDICT VERT\n";
    } else {
        std::cout << "VERDICT ROUGE\n";
    }

    return 0;
}
