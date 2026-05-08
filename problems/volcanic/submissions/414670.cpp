#include <bits/stdc++.h>
using namespace std;

int R, C, N, Sx, Sy, Ex, Ey;
vector<vector<int> > grid;

const pair<int, int> dirs[4] = {make_pair(0, 1), make_pair(0, -1), make_pair(1, 0), make_pair(-1, 0)};

bool safe(int K, int x, int y) {
    int rx = min(C, x + K), ry = min(R, y + K), lx = max(0, x - K - 1), ly = max(0, y - K - 1);
    return grid[rx][ry] + grid[lx][ly] == grid[rx][ly] + grid[lx][ry];
}

bool check(int K) {
    int nx, ny;
    pair<int, int> curr;
    vector<pair<int, int>> tocheck;
    tocheck.reserve(R * C - N);

    if (!safe(K, Sx, Sy) || !safe(K, Ex, Ey)) return false;

    tocheck.emplace_back(Sx, Sy);
    auto it = tocheck.begin();

    vector<vector<bool>> visited = vector<vector<bool>>(C + 1, vector<bool>(R + 1));

    while (it != tocheck.end()) {
        curr = *it;
        
        if (curr.first == Ex && curr.second == Ey) return true;

        for (pair<int, int> dir: dirs) {
            nx = dir.first + curr.first;
            ny = dir.second + curr.second;

            if (1 > nx || nx > C || 1 > ny || ny > R) continue;
            if (visited[nx][ny]) continue;

            if (safe(K, nx, ny)) {
                visited[nx][ny] = 1;
                tocheck.emplace_back(nx, ny);
            }
        }

        it++;
    }

    return false;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int X, Y, l = 0, r = 1000, m, ans;
    cin >> R >> C >> Sx >> Sy >> Ex >> Ey >> N;
    Sx++; Sy++; Ex++; Ey++;

    grid = vector<vector<int> >(C + 1, vector<int>(R + 1));

    while (N--) {
        cin >> X >> Y;
        grid[++X][++Y]++;

        if (X == Sx && Y == Sy || X == Ex && Y == Ey) {
            cout << -1;
            return 0;
        }
    }

    for (int i = 1; i <= C; i++) {
        for (int j = 1; j <= R; j++) {
            grid[i][j] = grid[i - 1][j] + grid[i][j - 1] - grid[i - 1][j - 1] + grid[i][j];
        }
    }

    if (!check(0)) {
        cout << -1;
        return 0;
    }

    while (l <= r) {
        m = (l + r) >> 1;
        if (check(m)) {
            ans = m;
            l = ++m;
        } else {
            r = --m;
        }
    }

    cout << ans;
    return 0;
}