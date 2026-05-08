#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n, q;
vector <vector <ll>> adj;
vector <ll> depth;
static ll twok[100005][20];

void dfs (ll a, ll p) {
    for (ll i = 0; i < 19; ++i) {
        if (twok[a][i] == -1) break;
        twok[a][i + 1] = twok[twok[a][i]][i];
    }
    for (auto i : adj[a]) {
        if (i != p) {
            twok[i][0] = a;
            depth[i] = depth[a] + 1;
            dfs(i, a);
        }
    }
}

ll kpar (ll a, ll k) {
    for (ll i = 0; i < 20; i++) {
        if (a == -1) break;
        if (k & (1 << i)) a = twok[a][i];
    }
    return a;
}

ll lca(ll a,ll b){
    if (depth[a] < depth[b]) swap(a,b);
    a = kpar(a, depth[a] - depth[b]);
    if (a == b) return a; // edge case where b is an ancestor of a
    for (ll k=19;k>=0;k--){
        if (twok[a][k] != twok[b][k]){
            a = twok[a][k]; b = twok[b][k];
        }
    }
    return twok[a][0];
}

ll queries (ll a, ll b) {
    ll com = lca(a, b);
    ll res = abs(depth[a] - depth[com]) + abs(depth[b] - depth[com]) + 1;
    return res;
}

int main () {
    ios_base::sync_with_stdio(0);
    cout.tie(0);cout.tie(0);
    memset(twok, -1, sizeof(twok));
    cin >> n;
    adj.resize(n);
    depth.resize(n, 0);
    for (ll i = 0; i < n - 1; i++) {
        ll a, b;
        cin >> a >> b;
        a--;b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(0, 0);
    cin >> q;
    while (q--) {
        ll a, b;
        cin >> a >> b;
        a--;b--;
        cout << queries(a, b) << "\n";
    }
    return 0;
}
