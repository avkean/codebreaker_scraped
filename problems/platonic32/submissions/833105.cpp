#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    ll x2, y2;
    cin >> R >> C >> x2 >> y2;

    vector<string> grid(R);
    for (int i = R - 1; i >= 0; i--) {
        cin >> grid[i];  // Input is reversed vertically
    }

    // visited[base_y][base_x] = first global coordinate that reached it
    vector<vector<pair<ll,ll>>> visited(R, vector<pair<ll,ll>>(C, {LLONG_MAX, LLONG_MAX}));

    queue<pair<ll,ll>> q;

    // Check starting position
    int start_bx = ((x2 % C) + C) % C;
    int start_by = ((y2 % R) + R) % R;

    if (grid[start_by][start_bx] == '#') {
        cout << "No\n";
        return 0;
    }

    q.push({x2, y2});
    visited[start_by][start_bx] = {x2, y2};

    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            ll nx = x + dx[d];
            ll ny = y + dy[d];

            int bx = ((nx % C) + C) % C;
            int by = ((ny % R) + R) % R;

            if (grid[by][bx] == '#') continue;

            if (visited[by][bx].first == LLONG_MAX) {
                visited[by][bx] = {nx, ny};
                q.push({nx, ny});
            } else {
                auto [ox, oy] = visited[by][bx];
                if (ox != nx || oy != ny) {
                    cout << "Yes\n";
                    return 0;
                }
            }
        }
    }

    cout << "No\n";
    return 0;
}
