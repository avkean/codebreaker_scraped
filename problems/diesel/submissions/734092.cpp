#include <bits/stdc++.h>
using namespace std;

struct State {
    int fuel;  // remaining fuel
    int x, y;
    bool operator<(const State &other) const {
        return fuel < other.fuel; // max-heap (priority_queue gives max)
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;
    vector<vector<int>> A(m, vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }

    const int TRUCK_WEIGHT = 8000;   // kg
    const int START_FUEL = 25000;    // liters
    const int START_MASS = TRUCK_WEIGHT + START_FUEL;

    // directions: East, South, West
    int dx[3] = {0, 1, 0};
    int dy[3] = {1, 0, -1};

    vector<vector<int>> best(m, vector<int>(n, -1));
    priority_queue<State> pq;
    pq.push({START_FUEL, 0, 0});
    best[0][0] = START_FUEL;

    while (!pq.empty()) {
        auto [fuel, x, y] = pq.top();
        pq.pop();

        if (fuel < best[x][y]) continue; // already found better state
        if (x == m - 1 && y == n - 1) {
            cout << fuel << "\n";
            return 0;
        }

        int mass = TRUCK_WEIGHT + fuel;

        for (int dir = 0; dir < 3; dir++) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;

            int cost = 10; // base
            int dh = A[nx][ny] - A[x][y];
            if (dh > 0) {
                int tons = mass / 1000;        // floor
                cost += 4 * (dh / 100) * tons;
            }

            if (fuel >= cost) {
                int nfuel = fuel - cost;
                if (nfuel > best[nx][ny]) {
                    best[nx][ny] = nfuel;
                    pq.push({nfuel, nx, ny});
                }
            }
        }
    }

    cout << -1 << "\n";
    return 0;
}
