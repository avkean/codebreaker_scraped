#include <bits/stdc++.h>
using namespace std;


struct Tree {
    int n;
    vector<vector<int>> adj;
    vector<int> sub;
    vector<int> centroids;

    // Shared across BOTH trees so equal shapes get equal ids.
    static map<vector<int>, int> hasher;

    Tree(int n = 0) : n(n), adj(n), sub(n, 0) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs_centroid(int u, int p) {
        sub[u] = 1;
        bool is_centroid = true;

        for (int v : adj[u]) {
            if (v == p) continue;
            dfs_centroid(v, u);
            sub[u] += sub[v];
            if (sub[v] > n / 2) is_centroid = false;
        }
        if (n - sub[u] > n / 2) is_centroid = false;
        if (is_centroid) centroids.push_back(u);
    }

    vector<int> get_centroids() {
        centroids.clear();
        dfs_centroid(0, -1);
        return centroids;
    }

    static int hashify(vector<int> &x) {
        sort(x.begin(), x.end());
        auto it = hasher.find(x);
        if (it != hasher.end()) return it->second;
        int id = (int)hasher.size() + 1;
        hasher.emplace(x, id);
        return id;
    }

    int hash_subtree(int u, int p) {
        vector<int> children;
        children.reserve(adj[u].size());
        for (int v : adj[u]) {
            if (v == p) continue;
            children.push_back(hash_subtree(v, u));
        }
        return hashify(children);
    }
};

map<vector<int>, int> Tree::hasher;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;

    Tree t1(N), t2(N);

    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        t1.add_edge(u, v);
    }
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        t2.add_edge(u, v);
    }

    vector<int> c1 = t1.get_centroids();
    vector<int> c2 = t2.get_centroids();
	
    Tree::hasher.clear();

    vector<int> h1, h2;
    for (int r : c1) h1.push_back(t1.hash_subtree(r, -1));
    for (int r : c2) h2.push_back(t2.hash_subtree(r, -1));

    sort(h1.begin(), h1.end());
    sort(h2.begin(), h2.end());

    cout << (h1 == h2 ? "Yes\n" : "No\n");
    return 0;
}
