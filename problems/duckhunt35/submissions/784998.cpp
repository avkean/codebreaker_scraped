#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int N; cin >> N;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    if (N == 1) {
        cout << 1 << "\n";
        cout << "1 1\n";
        return 0;
    }

    vector<int> parent(N + 1, 0), order;

    stack<int> st;
    st.push(1);
    parent[1] = 0;

    while (!st.empty()) {
        int u = st.top();
        st.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push(v);
        }
    }

    reverse(order.begin(), order.end()); // children -> parent

    vector<char> bomb(N + 1, false);
    for (int u : order) {
        if (bomb[u]) continue;

        int rem_children = 0; // # of children not bombed
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            if (!bomb[v]) rem_children++;
        }

        if (rem_children >= 3) {
            bomb[u] = true;
        } else if (rem_children == 2 && parent[u] != 0) {
            bomb[parent[u]] = true;
        }
    }

    vector<pair<int, int>> actions;
    actions.reserve(5 * N / 4);

    // Bomb phase: for each bombed vertex x, do 1 x then 2 x.
    for (int x = 1; x <= N; x++) {
        if (!bomb[x]) continue;
        actions.push_back({1, x});
        actions.push_back({2, x});
    }

    vector<int> deg(N + 1, 0);
    for (int u = 1; u <= N; u++) {
        if (bomb[u]) continue;
        int d = 0;
        for (int v : adj[u]) {
            if (!bomb[v]) d++;
        }
        deg[u] = d;
    }

    vector<char> vis(N + 1, false);

    for (int s = 1; s <= N; s++) {
        if (bomb[s] || vis[s]) continue;
        if (deg[s] > 1) continue;
        // find endpoint, deg[s] ==1

        int prev = 0;
        int cur = s;
        while (cur != 0) {
            actions.push_back({1, cur});
            vis[cur] = true;

            int nxt = 0;
            for (int v : adj[cur]) {
                if (bomb[v] || v == prev) continue;
                nxt = v;
                break;
            }
            prev = cur;
            cur = nxt;
        }
    }

    cout << actions.size() << "\n";
    for (auto [t, x] : actions) {
        cout << t << " " << x << "\n";
    }
}
