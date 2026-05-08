#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Node {
    int x, y;
};

int n;
char grid[35][35];

vector<Node> food;
Node start, bed;

int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};

int dist[15][35][35];

void bfs(Node src, int d[35][35]) {
    queue<Node> q;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i][j] = -1;

    d[src.x][src.y] = 0;
    q.push(src);

    while (!q.empty()) {
        Node cur = q.front();
        q.pop();

        for (int k = 0; k < 4; k++) {
            int nx = cur.x + dx[k];
            int ny = cur.y + dy[k];

            if (nx < 0 || ny < 0 || nx >= n || ny >= n) continue;
            if (grid[nx][ny] == 'X') continue;
            if (d[nx][ny] != -1) continue;

            d[nx][ny] = d[cur.x][cur.y] + 1;
            q.push({nx, ny});
        }
    }
}

int getDist(Node a, Node b, int d[35][35]) {
    return d[b.x][b.y];
}

int main() {
    cin >> n;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];

            if (grid[i][j] == 'S') start = {i, j};
            if (grid[i][j] == 'B') bed = {i, j};
            if (grid[i][j] == 'F') food.push_back({i, j});
        }
    }

    int k = food.size();

    vector<Node> all;
    all.push_back(start);
    for (auto f : food) all.push_back(f);
    all.push_back(bed);

    int m = k + 2;

    vector<vector<int>> cost(m, vector<int>(m, -1));

    int temp[35][35];

    for (int i = 0; i < m; i++) {
        bfs(all[i], temp);
        for (int j = 0; j < m; j++) {
            cost[i][j] = temp[all[j].x][all[j].y];
        }
    }

    vector<int> perm;
    for (int i = 0; i < k; i++) perm.push_back(i + 1);

    int ans = 1e9;

    do {
        int cur = 0; // start index
        int total = 0;
        bool ok = true;

        // S → foods
        for (int i = 0; i < k; i++) {
            int nxt = perm[i];
            if (cost[cur][nxt] == -1) {
                ok = false;
                break;
            }
            total += cost[cur][nxt];
            cur = nxt;
        }

        // last food → bed
        if (ok && cost[cur][k + 1] != -1) {
            total += cost[cur][k + 1];
            ans = min(ans, total);
        }

    } while (next_permutation(perm.begin(), perm.end()));

    if (ans == 1e9) cout << -1 << "\n";
    else cout << ans << "\n";

    return 0;
}