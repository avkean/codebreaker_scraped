#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"
void fastio() {
	ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
}
typedef vector<int> vi;
typedef vector<pair<int, int>> vii;
typedef vector<tuple<int, int, int>> vt3;
typedef vector<vector<tuple<int, int, int>>> cancervt3;
typedef vector<vector<int>> vvi;
typedef vector<vector<pair<int, int>>> vvii;
typedef vector<vector<pair<int, double>>> vvid;
typedef vector<bool> vb;
typedef set<int> si;
typedef map<int, int> mii;
typedef unordered_map<int, int> umii;
typedef priority_queue<int> pi;
typedef deque<int> di;
typedef set<pair<int, int>> sii;
typedef multiset<pair<int, int>> msii;
typedef pair<int, int> pii;
typedef priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pqDij;
typedef priority_queue<int, vector<int>, greater<int>> pqMin;

int n, q, LOG_N;
vi depth, dist;
vvii adj;
vvi twok;

void dfs(const int &node, const int& p) {
    twok[node][0] = p;
    for (const auto &[child, w]: adj[node]) {
        if (child == p) continue;
        dist[child] = dist[node] + w;
        depth[child] = depth[node] + 1;
        dfs(child, node);
    }
}

void build() {
    for (int i = 1; i <= LOG_N; i++) {
        for (int j = 0; j < n; j++) {
            twok[j][i] = twok[ twok[j][i-1] ][i-1];
        }
    }
}

int kthpar(int x, const int &k) {
    for (int i = 0; i <= LOG_N; i++) {
        if ((1<<i) & k) x = twok[x][i];
    }
    return x;
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a,b);
    a = kthpar(a, depth[a] - depth[b]);
    if (a == b) return a;
    
    for (int j = LOG_N; j >= 0; j--) {
        if (twok[a][j] == twok[b][j]) continue;
        a = twok[a][j];
        b = twok[b][j];
    }
    return twok[a][0];
}

void solve() {
    cin >> n >> q;
    LOG_N = log2(n) + 1;
    depth.resize(n, 0);
    dist.resize(n, 0);
    adj.resize(n);
    twok.resize(n, vi(LOG_N+1, 0));
    
    for (int i = 0; i < n-1; i++) {
        int u, v, w; cin >> u >> v >> w; v--; u--;
        adj[u].emplace_back(v,w);
        adj[v].emplace_back(u,w);
    }
    
    dfs(0,0);
    build();
    
    while (q--) {
        int a, b; cin >> a >> b; a--; b--;
        int anc = lca(a,b);
        cout << dist[a] + dist[b] - 2*dist[anc] << endl;
    }
}

int32_t main() {
    fastio();
    solve();
    return 0;
}

