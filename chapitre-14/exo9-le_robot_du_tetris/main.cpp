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

vector<Cell> tourner(const vector<Cell>& base, int fois) {
    vector<Cell> res = base;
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

bool collision(const vector<string>& grid, const vector<Cell>& cells, int x, int y) {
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
    vector<string> grid(H);
    for (int i = 0; i < H; i++) {
        cin >> grid[i];
    }

    int n = 0;
    cin >> n;

    int totalLignes = 0;
    int score = 0;
    const int points[5] = {0, 40, 100, 300, 1200};

    for (int k = 1; k <= n; k++) {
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

        bool trouve = false;
        int meilleureNote = 0;
        int meilleureRot = 0;
        int meilleureCol = 0;
        int meilleuresLignes = 0;
        vector<string> meilleureGrille;

        for (int rot = 0; rot < 4; rot++) {
            vector<Cell> cells = tourner(base, rot);
            int minCx = 3;
            for (const Cell& c : cells) {
                if (c.cx < minCx) {
                    minCx = c.cx;
                }
            }

            for (int x = -3; x <= W - 1; x++) {
                int y = -4;
                if (collision(grid, cells, x, y)) {
                    continue;
                }
                while (!collision(grid, cells, x, y + 1)) {
                    y++;
                }

                bool dehors = false;
                for (const Cell& c : cells) {
                    if (y + c.cy < 0) {
                        dehors = true;
                    }
                }
                if (dehors) {
                    continue;
                }

                vector<string> g = grid;
                for (const Cell& c : cells) {
                    g[y + c.cy][x + c.cx] = '#';
                }

                int lignes = 0;
                int r = H - 1;
                while (r >= 0) {
                    if (g[r].find('.') == string::npos) {
                        g.erase(g.begin() + r);
                        g.insert(g.begin(), string(W, '.'));
                        lignes++;
                    } else {
                        r--;
                    }
                }

                int haut = H;
                for (int j = 0; j < H; j++) {
                    if (g[j].find('#') != string::npos) {
                        haut = j;
                        break;
                    }
                }
                int hauteur = H - haut;

                int trous = 0;
                for (int i = 0; i < W; i++) {
                    bool vu = false;
                    for (int j = 0; j < H; j++) {
                        if (g[j][i] == '#') {
                            vu = true;
                        } else if (vu) {
                            trous++;
                        }
                    }
                }

                int note = trous + hauteur;
                if (!trouve || note < meilleureNote) {
                    trouve = true;
                    meilleureNote = note;
                    meilleureRot = rot;
                    meilleureCol = x + minCx;
                    meilleuresLignes = lignes;
                    meilleureGrille = g;
                }
            }
        }

        if (!trouve) {
            cout << "PIECE " << k << " PERDU\n";
            break;
        }

        grid = meilleureGrille;
        totalLignes += meilleuresLignes;
        score += points[meilleuresLignes];
        cout << "PIECE " << k << " ROTATION " << meilleureRot << " COLONNE "
             << meilleureCol << " LIGNES " << meilleuresLignes << " NOTE "
             << meilleureNote << "\n";
    }

    cout << "LIGNES " << totalLignes << "\n";
    cout << "SCORE " << score << "\n";
    return 0;
}