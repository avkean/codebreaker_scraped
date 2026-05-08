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
const int N = 1e5 + 5;
map<int, vi> adj[N];
int n,m;
vector<map<int, int>> d(N);
int travel() {
	d[1][0] = 0;
	deque<pii> dq;
	dq.pb({1, 0}); //{node, company}
	while(!dq.empty()) {
		int u = dq.front().fi, c=dq.front().se; 
		dq.pop_front();
		if(u==n) return d[u][c];
		if(c==0) {
		  for(pair<int, vi> mp : adj[u]) {
		    for(int v : mp.se) {
		      if(!d[v].count(mp.fi) || d[v][mp.fi]>d[u][c]+1) {
		        d[v][mp.fi] = d[u][c] + 1;
		        dq.push_back({v, mp.fi});
		      }
		    }
		  }
		} else {
			if(!d[u].count(0) || d[u][0]>d[u][c]) {
				d[u][0] = d[u][c];
				dq.push_front({u, 0});
			}
			
			for(int v : adj[u][c]) {
			  if(!d[v].count(c) || d[v][c]>d[u][c]) {
			    d[v][c] = d[u][c];
			    dq.push_front({v, c});
			  }
			}
		}
	}
	return -1;
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n>>m;
    rep(i,1,m) {
		int u,v,c;
		cin>>u>>v>>c;
		adj[u][c].pb(v);
		adj[v][c].pb(u);
	}
	cout << travel();
    return 0;
}