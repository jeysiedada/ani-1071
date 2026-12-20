#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int W = 0;
    int H = 0;
    cin >> W >> H;

    vector<string> grid(H);
    for (int i = 0; i < H; i++) {
        cin >> grid[i];
    }

    int x = 0;
    int y = 0;
    int restantes = 0;
    for (int j = 0; j < H; j++) {
        for (int i = 0; i < W; i++) {
            if (grid[j][i] == 'P') {
                x = i;
                y = j;
                grid[j][i] = '.';
            } else if (grid[j][i] == 'o') {
                restantes++;
            }
        }
    }

    int victoire = (restantes == 0) ? 0 : -1;

    int n = 0;
    cin >> n;
    for (int k = 1; k <= n; k++) {
        int dx = 0;
        int dy = 0;
        cin >> dx >> dy;

        int nx = x + dx;
        if (dx != 0 && nx >= 0 && nx < W && y >= 0 && y < H && grid[y][nx] != '#') {
            x = nx;
            if (grid[y][x] == 'o') {
                grid[y][x] = '.';
                restantes--;
            }
        }

        int ny = y + dy;
        if (dy != 0 && ny >= 0 && ny < H && x >= 0 && x < W && grid[ny][x] != '#') {
            y = ny;
            if (grid[y][x] == 'o') {
                grid[y][x] = '.';
                restantes--;
            }
        }

        cout << x << " " << y << " RESTE ";
        if (restantes == 0) {
            cout << "AUCUNE";
        } else {
            for (int b = 0; b < restantes; b++) {
                cout << "|";
            }
        }
        cout << "\n";

        if (restantes == 0 && victoire == -1) {
            victoire = k;
        }
    }

    if (victoire >= 0) {
        cout << "GAGNE AU PAS " << victoire << "\n";
    } else {
        cout << "PAS ENCORE GAGNE\n";
    }
    return 0;
}