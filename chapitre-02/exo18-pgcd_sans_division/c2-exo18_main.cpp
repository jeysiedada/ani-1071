#include <iostream>
using namespace std;

// PGCD par soustractions successives.
int pgcd_soustraction(int a, int b, int& tours)
{
    tours = 0;

    while (a != b)
    {
        if (a > b)
            a = a - b;
        else
            b = b - a;

        tours++;
    }

    return a;
}

// PGCD avec l'algorithme d'Euclide (reste de la division).
int pgcd_euclide(int a, int b, int& tours)
{
    tours = 0;

    while (b != 0)
    {
        int x = a % b;
        a = b;
        b = x;
        tours++;
    }

    return a;
}

int main()
{
    const int valeurs[2][2] = {
        {107, 462},
        {1000000, 1}
    };

    for (int i = 0; i < 2; i++)
    {
        int a = valeurs[i][0];
        int b = valeurs[i][1];
        int tours_soustraction;
        int tours_euclide;

        int resultat_soustraction =
            pgcd_soustraction(a, b, tours_soustraction);

        int resultat_euclide =
            pgcd_euclide(a, b, tours_euclide);

        cout << "Pour (" << a << ", " << b << ") :" << endl;
        cout << "PGCD par soustractions = "
             << resultat_soustraction << endl;
        cout << "Nombre de tours (soustractions) = "
             << tours_soustraction << endl;
        cout << "PGCD par Euclide = "
             << resultat_euclide << endl;
        cout << "Nombre de tours (Euclide) = "
             << tours_euclide << endl;
        cout << endl;
    }

    return 0;
}
