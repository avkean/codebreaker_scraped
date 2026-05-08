#include "archaeologist.h"
#include <bits/stdc++.h>
using namespace std;

void dfs(int u, vector<vector<int>> &adj, vector<int> &lc) {
    if (adj[u].empty()) lc[u] = 1;
    for (int v : adj[u]) {
        dfs(v, adj, lc);
        lc[u] += lc[v];
    }
}

void archaeologist(int N, int K, int L, vector<int> map, int lightlevel, vector<int> paths) {
    vector<vector<int>> adj(N);
    for (int u = 1; u < N; u++) {
        adj[map[u]].push_back(u);
    }

    vector<int> lc(N);
    dfs(0, adj, lc);

    // begin traversing
    int u = 0;
    while (true) {
        if (paths.empty()) {
            set_light(L);
            break;
        }

        int ci = -1, deficit = 2000000000;
        int visited_paths = 0;
        int sum_deficit = 0;
        for (int i = 0; i < (int) paths.size(); i++) {
            if (paths[i] != 0) visited_paths++;
            if (paths[i] < deficit) deficit = paths[i], ci = i;
            sum_deficit += L - paths[i];
        }
        int new_light = max(L - sum_deficit + 1, L - (lc[u] - visited_paths) + 1);
        set_light(min(L, max(0, new_light)));
        if (ci == -1) break;
        auto [v, new_paths] = take_path(ci);
        paths = new_paths;
        u = v;
    }
}