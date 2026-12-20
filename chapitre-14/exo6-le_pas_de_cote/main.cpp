#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Cell {
    int cx;
    int cy;
};

int W = 0;
int H = 0;
vector<string> grid;

vector<Cell> tourner(const vector<Cell>& cells, int fois) {
    vector<Cell> res = cells;
    for (int k = 0; k < fois; k++) {
        for (Cell& c : res) {
            int ncx = 3 - c.cy;
            int ncy = c.cx;
            c.cx = ncx;
            c.cy = ncy;
        }
    }
    return res;
}

bool collision(const vector<Cell>& base, int rot, int x, int y) {
    vector<Cell> cells = tourner(base, rot);
    for (const Cell& c : cells) {
        int gx = x + c.cx;
        int gy = y + c.cy;
        if (gx < 0 || gx >= W || gy >= H) {
            return true;
        }
        if (gy >= 0 && grid[gy][gx] == '#') {
            return true;
        }
    }
    return false;
}

int main() {
    cin >> W >> H;
    grid.resize(H);
    for (int i = 0; i < H; i++) {
        cin >> grid[i];
    }

    vector<Cell> base;
    for (int cy = 0; cy < 4; cy++) {
        string line;
        cin >> line;
        for (int cx = 0; cx < 4; cx++) {
            if (line[cx] == 'x') {
                base.push_back({cx, cy});
            }
        }
    }

    int r = 0;
    int x = 0;
    int y = 0;
    cin >> r >> x >> y;
    r %= 4;

    int n = 0;
    cin >> n;

    int secours = 0;
    for (int i = 0; i < n; i++) {
        char a = 0;
        cin >> a;

        if (a == 'R') {
            int nr = (r + 1) % 4;
            const int decalages[3] = {0, -1, 1};
            const char* noms[3] = {"DIRECT", "GAUCHE", "DROITE"};
            bool accepte = false;
            for (int k = 0; k < 3; k++) {
                if (!collision(base, nr, x + decalages[k], y)) {
                    r = nr;
                    x += decalages[k];
                    if (decalages[k] != 0) {
                        secours++;
                    }
                    cout << "R " << noms[k] << "\n";
                    accepte = true;
                    break;
                }
            }
            if (!accepte) {
                cout << "R REFUSE\n";
            }
        } else {
            int dx = 0;
            int dy = 0;
            if (a == 'G') {
                dx = -1;
            } else if (a == 'D') {
                dx = 1;
            } else {
                dy = 1;
            }
            if (!collision(base, r, x + dx, y + dy)) {
                x += dx;
                y += dy;
                cout << a << " OK\n";
            } else {
                cout << a << " REFUSE\n";
            }
        }
    }

    cout << "ROTATION " << r << " X " << x << " Y " << y << "\n";
    cout << "SECOURS " << secours << "\n";
    return 0;
}