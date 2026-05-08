#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef vector<int> veci;
typedef vector<ll> vecll;
#define fi first
#define se second
#define vec vector
#define pq priority_queue

const int maxn = 500'000;
veci adj[maxn];
int subtree_size[maxn], par[maxn], max_subtree[maxn], centroid[maxn], alt_centroid[maxn];
// subtree, centroid
bool is_centroid(int x, int c) {
    return (subtree_size[x] - subtree_size[c])*2 <= subtree_size[x] && max_subtree[c]*2 <= subtree_size[x];
}
void dfs1(int v, int p) {
    max_subtree[v] = 0;
    subtree_size[v] = 1;
    for (int i : adj[v]) {
        dfs1(i, v);
        subtree_size[v] += subtree_size[i];
        max_subtree[v] = max(max_subtree[v], subtree_size[i]);
    }
}
void dfs_centroid(int v) {
    if (subtree_size[v] == 1) {
        centroid[v] = v;
		alt_centroid[v] = -1;
    } else {
        int curr=0;
        for (int i=0; i<adj[v].size(); i++) {
            dfs_centroid(adj[v][i]);
            if (subtree_size[adj[v][curr]] < subtree_size[adj[v][i]]) {
                curr = i;
            }
        }
        int c = centroid[adj[v][curr]];
        while (!is_centroid(v, c)) {
            c = par[c];
        }
        if (par[c] != -1 && c != v) {
            if (is_centroid(v, par[c])) alt_centroid[v]=par[c];
            else alt_centroid[v]=-1;
        } else {
            alt_centroid[v] = -1;
        }
        centroid[v] = c;
    }
}

int main() {
	ios_base::sync_with_stdio(false); cin.tie(0);
    int n, q;
    cin >> n >> q;
    par[0] = -1;
    for (int i=1; i<n; i++) {
        int v;
        cin >> v;
        par[i] = --v;
        adj[v].push_back(i);
    }
    dfs1(0, -1);
    dfs_centroid(0);
    for (int i=0; i<q; i++) {
        if (alt_centroid[i] == -1) cout << 1 << '\n' << centroid[i]+1 << '\n';
		else cout << 2 << '\n' << centroid[i]+1 << ' ' << alt_centroid[i]+1 << '\n';
    }
	return 0;
}