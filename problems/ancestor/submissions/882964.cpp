#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
const int LOG = 18; // 2^17 > 100,000

vector<int> adj[MAXN];
int up[MAXN][LOG];
int depth[MAXN];

void dfs(int u, int p, int d) {
    depth[u] = d;
    up[u][0] = p;
    for (int i = 1; i < LOG; i++) {
        if (up[u][i - 1] != -1)
            up[u][i] = up[up[u][i - 1]][i - 1];
        else
            up[u][i] = -1;
    }
    for (int v : adj[u]) {
        if (v != p) dfs(v, u, d + 1);
    }
}

int getKthParent(int x, int k) {
    if (k > depth[x]) return -1;
    for (int i = 0; i < LOG; i++) {
        if ((k >> i) & 1) {
            x = up[x][i];
            if (x == -1) break;
        }
    }
    return x;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Initialize lifting table with -1 (no parent)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < LOG; j++) up[i][j] = -1;
    }

    // Root the tree at 0
    dfs(0, -1, 0);

    int q;
    cin >> q;
    while (q--) {
        int x, k;
        cin >> x >> k;
        cout << getKthParent(x, k) << "\n";
    }

    return 0;
}
