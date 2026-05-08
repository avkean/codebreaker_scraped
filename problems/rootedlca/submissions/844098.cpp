#include <bits/stdc++.h>
using namespace std;
#define ll long long
vector<vector<ll>> adj;
vector<vector<ll>> twok;
vector<ll> depth;
void dfs(ll v, ll parent){
    // Parent twok is always guaranteed to be complete, and we generate our twok with them only.
    twok[v][0] = parent;
    for (ll k = 1; k < 20; k++){
        if (twok[v][k-1] == -1) break; // We have no previous result already.
        twok[v][k] = twok[twok[v][k-1]][k-1];
    }

    for (auto node: adj[v]){
        if (node == parent)
            continue;
        depth[node] = depth[v] + 1; // Set depth of root to 0 first.
        dfs(node, v);
    }
}
void init_twok(ll root){
    // You must call this with your adj list filled already.
    // Populates twok and depth.
    ll n = adj.size();
    twok.resize(n, vector<ll>(20, -1)); // up to the 2^20th ancestor lol.
    depth.resize(n);
    depth[root] = 0;
    dfs(root, -1);
}
// O(log k)
ll kth_ancestor(ll v, ll k){
    for (ll d = 0; d<20; d++){
        if (k & (1 << d)){ // If this power of 2 is a component of k
            v = twok[v][d];
            if (v == -1)
                return -1;
        }
    }
    return v;
}
// O(log nodes)
ll lca(ll a, ll b){
    // Invariant: a is further from the root or equally far.
    if (depth[a] < depth[b]) swap(a, b); 
    a = kth_ancestor(a, depth[a] - depth[b]); // Move a up to same depth as b
    if (a == b) return a; // b is an ancestor of a.

    for (ll k = 19; k>=0; k--){
        // Keep shifting up as long as the node is different
        if (twok[a][k] != twok[b][k]){
            a = twok[a][k];
            b = twok[b][k];
        }
    }

    // Guaranteed to be right below ancestor now.
    return twok[a][0];
}

int main() {
    cin.tie(0);
    cout.sync_with_stdio(false);
    int N, Q;
    cin >> N >> Q;
    adj.resize(N);
    for (int i=0;i<N-1;i++) {
        ll A, B;
        cin >> A >> B;
        adj[A-1].push_back(B-1);
        adj[B-1].push_back(A-1);
    }
    init_twok(0);
    for (int i=0;i<Q;i++) {
        int r, a, b;
        cin >> r >> a >> b;
        if (r == 1) { cout << lca(a-1,b-1)+1 << '\n';
        continue; }
        int lca1 = lca(a-1,b-1);
        int lca2 = lca(a-1,r-1);
        int lca3 = lca(b-1,r-1);
        int mind = max(max(depth[lca1],depth[lca2]),depth[lca3]);
        int ans;
        if (mind == depth[lca1]) ans = lca1;
        else if (mind == depth[lca2]) ans = lca2;
        else if (mind == depth[lca3]) ans = lca3;
        cout << ans+1 << '\n';
    }
    return 0;
}