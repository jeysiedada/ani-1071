
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    srand(time(0));

    int nombre = rand() % 100 + 1;
    int proposition;
    int essais = 0;

    cout << "Devinez le nombre entre 1 et 100 !" << endl;

    do
    {
        cout << "Votre proposition : ";
        cin >> proposition;

        essais++;

        if (proposition < nombre)
        {
            cout << "Plus !" << endl;
        }
        else if (proposition > nombre)
        {
            cout << "Moins !" << endl;
        }
        else
        {
            cout << "Bravo ! Vous avez trouve le nombre." << endl;
            cout << "Nombre d'essais : " << essais << endl;
        }

    } while (proposition != nombre);

    return 0;
}
