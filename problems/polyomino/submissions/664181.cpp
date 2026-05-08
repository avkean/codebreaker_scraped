#include <bits/stdc++.h>
using namespace std;

using Poly = vector<string>;

int N = 4;

vector<Poly> getRotations(const Poly &p) {
    vector<Poly> res;
    Poly cur = p;
    for (int r = 0; r < 4; ++r) {
        int minRow = 4, maxRow = -1, minCol = 4, maxCol = -1;
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                if (cur[i][j] == '#') {
                    minRow = min(minRow, i);
                    maxRow = max(maxRow, i);
                    minCol = min(minCol, j);
                    maxCol = max(maxCol, j);
                }
        Poly trimmed;
        for (int i = minRow; i <= maxRow; ++i)
            trimmed.push_back(cur[i].substr(minCol, maxCol - minCol + 1));
        res.push_back(trimmed);
        Poly next(4, string(4, '.'));
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                next[j][3 - i] = cur[i][j];
        cur = next;
    }
    return res;
}

bool canPlace(const Poly &p, int x, int y, vector<string> &grid) {
    int h = p.size(), w = p[0].size();
    if (x + h > N || y + w > N) return false;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (p[i][j] == '#' && grid[x + i][y + j] == '#') return false;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (p[i][j] == '#') grid[x + i][y + j] = '#';
    return true;
}

void remove(const Poly &p, int x, int y, vector<string> &grid) {
    int h = p.size(), w = p[0].size();
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (p[i][j] == '#') grid[x + i][y + j] = '.';
}

bool check(const vector<Poly> &p1, const vector<Poly> &p2, const vector<Poly> &p3) {
    for (const auto &a : p1)
        for (int ax = 0; ax < N; ++ax)
            for (int ay = 0; ay < N; ++ay)
                for (const auto &b : p2)
                    for (int bx = 0; bx < N; ++bx)
                        for (int by = 0; by < N; ++by)
                            for (const auto &c : p3)
                                for (int cx = 0; cx < N; ++cx)
                                    for (int cy = 0; cy < N; ++cy) {
                                        vector<string> grid(N, string(N, '.'));
                                        if (!canPlace(a, ax, ay, grid)) continue;
                                        if (!canPlace(b, bx, by, grid)) {
                                            remove(a, ax, ay, grid);
                                            continue;
                                        }
                                        if (!canPlace(c, cx, cy, grid)) {
                                            remove(a, ax, ay, grid);
                                            remove(b, bx, by, grid);
                                            continue;
                                        }
                                        // Check if fully filled
                                        bool full = true;
                                        for (int i = 0; i < N; ++i)
                                            for (int j = 0; j < N; ++j)
                                                if (grid[i][j] == '.') full = false;
                                        if (full) return true;
                                        remove(a, ax, ay, grid);
                                        remove(b, bx, by, grid);
                                        remove(c, cx, cy, grid);
                                    }
    return false;
}

int main() {
    vector<Poly> poly(3, Poly(4));
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            cin >> poly[i][j];

    vector<Poly> p1 = getRotations(poly[0]);
    vector<Poly> p2 = getRotations(poly[1]);
    vector<Poly> p3 = getRotations(poly[2]);

    if (check(p1, p2, p3)) cout << "Yes\n";
    else cout << "No\n";
    return 0;
}
