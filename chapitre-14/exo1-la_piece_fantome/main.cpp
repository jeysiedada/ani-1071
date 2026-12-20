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
vector<Cell> cells;
int px = 0;
int py = 0;

bool collision(int dy) {
    for (const Cell& c : cells) {
        int gx = px + c.cx;
        int gy = py + c.cy + dy;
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

    for (int cy = 0; cy < 4; cy++) {
        string line;
        cin >> line;
        for (int cx = 0; cx < 4; cx++) {
            if (line[cx] == 'x') {
                cells.push_back({cx, cy});
            }
        }
    }

    int r = 0;
    cin >> r >> px >> py;

    for (int k = 0; k < r % 4; k++) {
        for (Cell& c : cells) {
            int ncx = 3 - c.cy;
            int ncy = c.cx;
            c.cx = ncx;
            c.cy = ncy;
        }
    }

    if (collision(0)) {
        cout << "COLLISION\n";
        return 0;
    }

    int d = 0;
    while (!collision(d + 1)) {
        d++;
    }

    cout << "DESCENTE " << d << "\n";

    vector<string> out = grid;
    for (const Cell& c : cells) {
        int gx = px + c.cx;
        int gy = py + c.cy + d;
        if (gy >= 0 && gy < H) {
            out[gy][gx] = '+';
        }
    }
    for (const Cell& c : cells) {
        int gx = px + c.cx;
        int gy = py + c.cy;
        if (gy >= 0 && gy < H) {
            out[gy][gx] = '@';
        }
    }

    for (int i = 0; i < H; i++) {
        cout << out[i] << "\n";
    }
    return 0;
}