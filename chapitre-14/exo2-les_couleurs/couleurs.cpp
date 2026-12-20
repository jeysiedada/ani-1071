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

    char palette[256] = {0};
    for (int i = 0; i < 7; i++) {
        string forme;
        string symbole;
        cin >> forme >> symbole;
        palette[static_cast<unsigned char>(forme[0])] = symbole[0];
    }

    int cases = 0;
    for (int i = 0; i < H; i++) {
        string line;
        for (char c : grid[i]) {
            if (c == '.') {
                line += '.';
            } else {
                line += palette[static_cast<unsigned char>(c)];
                cases++;
            }
        }
        cout << line << "\n";
    }
    cout << "CASES " << cases << "\n";
    return 0;
}