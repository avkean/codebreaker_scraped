#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fastt ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define p push
#define pb push_back
#define fi first
#define se second
#define PQ priority_queue
typedef pair<int, int> ii;
typedef vector<int> V;
typedef vector<vector<int>> VV;
typedef tuple<int, int> edge;
const int INF = 1e15;
const int MOD = 1e9 + 7;

int rnk[1'000'005];
int parent[1'000'005];
int adj[1'000'005];
int visited[1'000'005]; //bool
V ans;
//ufds, path compression, O(n) sol

int findset(int x) {
    if(parent[x] == x) return x;
    return parent[x] = findset(parent[x]);
}

void mergeset(int a, int b) {
    int x = findset(a); int y = findset(b);
    if(x == y) return;
    if(rnk[x] < rnk[y]) swap(x, y);
    parent[y] = x;
    rnk[x] += rnk[y];
}

int solve(int x) {
    if(visited[x] == 1) {
        ans.pb(x);
        return x;
    }
    visited[x] = 1;
    int stat = solve(adj[x]);
    if(x == stat) stat = -1;
    else if(stat > -1) ans.pb(x);
    return stat;
}

int32_t main() {
    fastt
    int n; cin >> n;
    memset(visited, 0, sizeof(visited));
    for(int i = 1;i <= n;i++) {
        cin >> adj[i];
        parent[i] = i;
        rnk[i] = 1;
    }
    for(int i = 1;i <= n;i++) mergeset(i, adj[i]);
    int best = 1, curr = 1;
    for(int i = 1;i <= n;i++) {
        if(rnk[findset(i)] > best) {
            curr = i;
            best = rnk[findset(i)];
        }
    }
    solve(curr);
    cout << ans.size() << "\n";
    for(auto it : ans) cout << it << "\n";
    return 0;
}