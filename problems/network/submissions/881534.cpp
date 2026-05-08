#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup array<int, 3>
const int N = 2e5 + 5;
unordered_set<int> path[N];
vi adj[N], ans;
bool bomb[N];
int n,m;

void dfs(int u, int par) {
	for(int i : adj[u]) {
		if(i==par) continue;
		dfs(i, u);
		
		if(path[u].size() < path[i].size()) swap(path[u], path[i]);
		for(int j : path[i]) {
			if(path[u].count(j)) bomb[u] = 1;
			path[u].insert(j);
		}
	}

	if(bomb[u]) {
		ans.pb(u);
		path[u].clear();
	}
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n>>m;
    int a,b;
    rep(i,1,n-1) {
		cin>>a>>b;
		adj[a].pb(b);
		adj[b].pb(a);
	}
		
    rep(i,1,m) {
		cin>>a>>b;
		if(a==b) bomb[a] = 1;
		path[a].insert(i);
		path[b].insert(i);
	}
	
	dfs(1, 0);
	cout << ans.size() << "\n";
	for(int i : ans) cout << i << ' ';
    return 0;
}



