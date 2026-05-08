#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep0(i, n) for(int i = 0; i<n;i++)
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define pq priority_queue<int>
const int N = 200005;
int n,e,a,b,c,u,v;
int w[N];
vi adj[N];
void bfs(int s,vi &dist) {
	queue<int> q; q.push(s);
	dist[s] = 0;
	while(!q.empty()) {
		int cur = q.front();
		q.pop();
		for(int j : adj[cur]) {
			if(dist[j]==-1) {
				q.push(j);
				dist[j] = dist[cur]+1;
			}
		}
	}
}
signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cin>>n>>e>>a>>b>>c;
	rep(i,1,e) cin >> w[i];
	sort(w+1,w+e+1);
	rep(i,1,e) w[i] += w[i-1];
	rep0(i,e) {
		cin >> u >> v;
		adj[u].pb(v);
		adj[v].pb(u);
	}
	vi da(N,-1), db(N,-1), dc(N,-1);
	int ans = LLONG_MAX;
	bfs(a,da);
	bfs(b,db);
	bfs(c,dc);
	rep(i,1,n) {
		int t = da[i]+db[i]+dc[i];
		if(t<=e) ans = min(ans,w[db[i]]+w[t]);
	}
	cout << ans;
	return 0;
}
