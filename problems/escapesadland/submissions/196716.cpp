// ans.cpp 19 Dec 18, 11:41:24 100 0.26 Judging completed in 3.657s on AWS Oregon.
#include <iostream>
#include <tuple>
#include <queue>
using namespace std;

typedef pair<int, int> pi;
int N, S;
char G[810][810];
int D[810][810], D2[810][810];
int dy[] = {-1, 0, 0, 1}, dx[] = {0, -1, 1, 0};

pi B, F, T;

bool can(int X) {
    if (D[B.first][B.second] <= X) return false; // Already flooded
    for (int a = 0; a < N; ++a) for (int b = 0; b < N; ++b)
        D2[a][b] = -1;
    int y, x;
    queue<pi> Q;
    D2[B.first][B.second] = 0;
    Q.emplace(B.first, B.second);
    while (!Q.empty()) {
        tie(y, x) = Q.front();
        Q.pop();
        for (int a = 0; a < 4; ++a) {
            int ny = y + dy[a];
            int nx = x + dx[a];
            if (ny < 0 || ny >= N || nx < 0 || nx >= N) continue;
            if (G[ny][nx] == 'H') continue;
            if (~ D2[ny][nx]) continue;
            // Can I travel here?
            if (G[ny][nx] == 'T') return true;
            if (X + (D2[y][x] + 1) / S < D[ny][nx]) { // Won't flood
                D2[ny][nx] = D2[y][x] + 1;
                Q.emplace(ny, nx);
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> N >> S;
    queue<pi> Q;
    for (int a = 0; a < N; ++a) for (int b = 0; b < N; ++b) {
        cin >> G[a][b];
        D[a][b] = -1;
        if (G[a][b] == 'B') B = pi(a, b);
        else if (G[a][b] == 'T') T = pi(a, b);
        else if (G[a][b] == 'F') {
            Q.emplace(a, b);
            D[a][b] = 0;
        }
    }
    // Flood
    int y, x;
    while (!Q.empty()) {
        tie(y, x) = Q.front();
        Q.pop();
        for (int a = 0; a < 4; ++a) { // Neighbours
            int ny = y + dy[a];
            int nx = x + dx[a];
            if (ny < 0 || ny >= N || nx < 0 || nx >= N) continue;
            if (~ D[ny][nx]) continue; // Visited
            if (G[ny][nx] == 'T') continue; // Teleporter
            if (G[ny][nx] == 'H') continue; // Hole
            D[ny][nx] = D[y][x] + 1;
            Q.emplace(ny, nx);
        }
    }
    // BSTA
    int lo = 0, hi = N * N, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (can(mid)) ans = mid, lo = mid + 1;
        else hi = mid - 1;
    }
    cout << ans << "\n";
    return 0;
}