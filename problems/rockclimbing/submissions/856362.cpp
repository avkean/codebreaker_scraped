#include <bits/stdc++.h>
using namespace std;

const int MAXN = 505;
bitset<MAXN> reachable[MAXN];
int match[MAXN], vis[MAXN], timer;
vector<int> adj_match[MAXN];
int X[MAXN], Y[MAXN], S[MAXN];

// Standard Kuhn's Algorithm for Bipartite Matching
bool dfs(int u) {
    vis[u] = timer;
    for (int v : adj_match[u]) {
        if (match[v] == -1 || (vis[match[v]] != timer && dfs(match[v]))) {
            match[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin >> n;
    for (int i = 0; i < n; i++) cin >> X[i] >> Y[i] >> S[i];

    bool any_path = false;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            // Condition for a direct move
            if (Y[i] < Y[j] && max(abs(X[i] - X[j]), abs(Y[i] - Y[j])) <= max(S[i], S[j])) {
                reachable[i].set(j);
                any_path = true;
            }
        }
    }

    if (!any_path) {
        cout << -1 << endl;
        return 0;
    }

    // 1. Bitset Floyd-Warshall for Transitive Closure O(N^3 / 64)
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (reachable[i][k]) reachable[i] |= reachable[k];
        }
    }

    // 2. Build Bipartite Graph for Minimum Path Cover
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (reachable[i][j]) adj_match[i].push_back(j);
        }
    }

    // 3. Maximum Bipartite Matching
    int matching_size = 0;
    memset(match, -1, sizeof(match));
    for (int i = 0; i < n; i++) {
        timer++;
        if (dfs(i)) matching_size++;
    }

    // Max Antichain = N - Matching
    int max_antichain = n - matching_size;
    cout << max_antichain + 1 << endl;

    return 0;
}
