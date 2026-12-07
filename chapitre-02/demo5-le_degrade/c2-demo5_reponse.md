
#include <iostream>
using namespace std;

int main()
{
    const char caracteres[] = ".:-=+*#%@";

    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 60; x++)
        {
            int indice = x * 9 / 60;
            cout << caracteres[indice];
        }

        cout << endl;
    }

    return 0;
}
