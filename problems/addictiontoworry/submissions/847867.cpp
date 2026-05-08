#include<bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, a, b) for (int i = a; i < b; i++)

int dist[100005];
int curdist = 0;
bool visited[100005];
vector<pair<int,int>> adj[100005];

void dfs(pair<int,int> s) {
	if (visited[s.first]) return;
	visited[s.first] = true;
	curdist += s.second;
	dist[s.first] = curdist;
	for(auto u: adj[s.first]) {
		dfs(u);
	}
	curdist -= s.second;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int n; cin>>n;
    
    
    
    REP(i,0,n-1) {
		int a,b,c; cin>>a>>b>>c;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	int q,k; cin>>q>>k;
	
	dfs({k,0LL});
	
	REP(Q,0,q) {
		int x,y; cin>>x>>y;
		cout<<dist[x]+dist[y]<<"\n";
	}
	
       
}

