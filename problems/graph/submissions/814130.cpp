#include <bits/stdc++.h>
using namespace std;
#define int long long
pair<int,int> twok[17][100005];
// (2**kth parent, maximum weight of an edge from x to its parent)
int h[100005];
vector<pair<int,int>> adj[100005];
void dfs(int x, int p) {
	for(int i=1;i<17;i++) {
		if(twok[i-1][x].first==-1) twok[i][x]=twok[i-1][x];
		else {
			// go from x to its 2**(i-1) th parent
			// 2**(i-1)th to 2**ith parent
			twok[i][x].first=twok[i-1][twok[i-1][x].first].first;
			twok[i][x].second=max(twok[i-1][x].second,twok[i-1][twok[i-1][x].first].second);
		}
	}
	for(auto [i, wi]: adj[x]) if(i!=p) {
		twok[0][i]={x,wi};
		h[i] = h[x] + 1;
		dfs(i,x);
	}
}
pair<int,int> lift(int x, int k) {
	// (kth ancestor, maximum weight of an edge on path from x to kth ancestro)
	int maxW = 0;
	for(int i=0;i<17;i++) {
		if(k&(1<<i)) {
			maxW = max(maxW,twok[i][x].second);
			x = twok[i][x].first;
			if(x==-1)
				return {-1,-1};
		}
	}
	return {x,maxW};
}
pair<int,int> lca(int x, int y) {
	int maxW = 0;
	if(h[x]>h[y]) swap(x,y);
	pair<int,int> thing = lift(y,h[y]-h[x]);
	maxW=max(maxW,thing.second);
	y = thing.first;
	if(x==y) return {x,maxW};
	for(int i=16;i>=0;i--) {
		if(twok[i][x].first!=twok[i][y].first) {
			maxW=max(maxW,twok[i][x].second);
			x = twok[i][x].first;
			maxW=max(maxW,twok[i][y].second);
			y = twok[i][y].first;
		}
	}
	maxW = max(maxW,twok[0][x].second);
	maxW = max(maxW,twok[0][y].second);
	return {twok[0][x].first,maxW};
}
int ufds[100'005];
int find_set(int x) {
	if(ufds[x]==x) return x;
	return ufds[x]=find_set(ufds[x]);
}
bool merge(int x, int y) {
	x = find_set(x);
	y = find_set(y);
	if(x==y) return 0;
	ufds[x]=y;
	return 1;
}
signed main() {
	int n, e, q;
	cin >> n >> e;
	vector<vector<int>> edges;
	iota(ufds,ufds+100'005,0);
	long long s = 0;
	for(int i=0,x,y,w;i<e;i++) {
		cin >> x >> y >> w;
		edges.push_back({w,x,y});
	}
	sort(edges.begin(),edges.end());
	for(int i=0;i<e;i++) {
		if(merge(edges[i][1],edges[i][2])) {
			adj[edges[i][1]].push_back({edges[i][2],edges[i][0]});
			adj[edges[i][2]].push_back({edges[i][1],edges[i][0]});
			s += edges[i][0];
		}
	}
	for(int i=0;i<17;i++) twok[i][0]={-1,-1};
	dfs(1,-1);
	cin >> q;
	for(int i=0,a,b;i<q;i++) {
		cin >> a >> b;
		cout << s-lca(a,b).second << "\n";
	}
}