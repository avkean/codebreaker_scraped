#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

const int MAXN = 300005;
struct Edge { int u, v, id; };
vector<pair<int, int>> adj[MAXN];
int parent[MAXN], edge_to_up[MAXN], depth[MAXN], up[MAXN][20];
int dsu[MAXN], weights[MAXN];
bool is_tree_edge[MAXN];
int next_w = 1;

// DSU to skip already assigned tree edges
int find_dsu(int i) {
    return dsu[i] == i ? i : dsu[i] = find_dsu(dsu[i]);
}

void dfs(int u, int p, int d, int e_id) {
    depth[u] = d;
    up[u][0] = p;
    edge_to_up[u] = e_id;
    for (int i = 1; i < 20; i++) up[u][i] = up[up[u][i-1]][i-1];
    for (auto &edge : adj[u]) {
        if (edge.first != p) dfs(edge.first, u, d + 1, edge.second);
    }
}

int get_lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    for (int i = 19; i >= 0; i--) {
        if (depth[u] - (1 << i) >= depth[v]) u = up[u][i];
    }
    if (u == v) return u;
    for (int i = 19; i >= 0; i--) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

void assign_weight(int id) {
    if (weights[id] == 0) weights[id] = next_w++;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int N, E;
    cin >> N >> E;
    vector<Edge> all_edges(E + 1);
    for (int i = 1; i <= E; i++) {
        cin >> all_edges[i].u >> all_edges[i].v;
        all_edges[i].id = i;
    }

    for (int i = 0; i < N - 1; i++) {
        int r_id; cin >> r_id;
        is_tree_edge[r_id] = true;
        adj[all_edges[r_id].u].push_back({all_edges[r_id].v, r_id});
        adj[all_edges[r_id].v].push_back({all_edges[r_id].u, r_id});
    }

    dfs(1, 1, 0, 0);
    iota(dsu, dsu + N + 1, 0);

    for (int i = 1; i <= E; i++) {
        if (weights[i] != 0) continue;

        if (is_tree_edge[i]) {
            assign_weight(i);
            // Mark the deeper node as "processed" in DSU
            int u = all_edges[i].u, v = all_edges[i].v;
            int node = (depth[u] > depth[v]) ? u : v;
            dsu[node] = find_dsu(up[node][0]);
        } else {
            int u = all_edges[i].u, v = all_edges[i].v;
            int lca = get_lca(u, v);
            
            // Collect unassigned tree edges on path to LCA
            vector<int> path_edges;
            for (int curr : {u, v}) {
                curr = find_dsu(curr);
                while (depth[curr] > depth[lca]) {
                    path_edges.push_back(edge_to_up[curr]);
                    int next_node = find_dsu(up[curr][0]);
                    dsu[curr] = next_node; // Path compression
                    curr = next_node;
                }
            }
            sort(path_edges.begin(), path_edges.end());
            for (int e_id : path_edges) assign_weight(e_id);
            assign_weight(i);
        }
    }

    for (int i = 1; i <= E; i++) cout << weights[i] << (i == E ? "" : " ");
    cout << endl;

    return 0;
}
