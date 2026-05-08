#include <bits/stdc++.h>
using namespace std;
#define int long long
#define MAX LLONG_MAX
#define MIN LLONG_MIN
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pb push_back
#define pf push_front
const int mod = 1e9 + 7;
vector <int> v; // stones
vector <int> excess;
vector <vector <int>> adj;
void dfs(int x, int parent){ 
    excess[x] = v[x] - 1;
    for (auto neighbour : adj[x]) {
        if (neighbour != parent) {
            dfs(neighbour, x);
            excess[x] += excess[neighbour];
		}   
    } 
}
signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    int ans = 0;
    int root = 0;
    v.resize(n);
    excess.resize(n);
    adj.resize(n);
    for (int i = 0; i < n; i++){
        int x, y;
        cin >> x >> y;
        v[i] = y;
        if (x != -1){
            adj[x].pb(i);
        }
        else {
            root = i;
        }
    }
    excess[root] = 0;
    dfs(root, -1);
    for (int i = 0; i < n; i++){
        ans += abs(excess[i]);
    }
    cout << ans << endl;
}
