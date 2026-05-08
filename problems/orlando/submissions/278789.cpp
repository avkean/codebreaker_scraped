#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int n, c, t, q;
int ans[1000005], stuf[1000005];
vector <int> adj[100005];
int dep[200005], S[200005], up[200005], head[200005], sz[200005];

void dfs(int x, int par, int d){
	up[x] = par;
	sz[x] = 1;
	dep[x] = d;
	for(auto i : adj[x]){
		if(i == par)continue;
		dfs(i, x, d + 1);
		sz[x] += sz[i];
	}
}
int cnt;
void dfs2(int x, int par, int h){
	head[x] = h;
	S[x] = cnt++;
	int mx = 0, in = -1;
	for(int i=0;i<(int)adj[x].size();i++){
		if(adj[x][i] == par)continue;
		if(sz[adj[x][i]] > mx)mx = sz[adj[x][i]], in = i;
	}
	if(in == -1)return;
	dfs2(adj[x][in], x, h);
	for(int i=0;i<(int)adj[x].size();i++){
		if(i ==in || adj[x][i] == par)continue;
		dfs2(adj[x][i], x, adj[x][i]);
	}
}

struct node{
	int s, e, m, val;
	node *l, *r;
	node(int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1;
		if(s != e)l = new node(s, m), r = new node(m+1, e);
		val =0 ;
	}
	
	void upd(int p, int v){
		if(s == e)val ^= v;
		else{
			if(p <= m)l->upd(p, v);
			else r->upd(p, v);
			val = l->val | r->val;
		}
	}
	
	int qry(int a, int b){
		if(s == a && b == e)return val;
		else if(b <= m)return l->qry(a, b);
		else if(a > m)return r->qry(a, b);
		else return (l->qry(a, m) | r->qry(m+1, b));
	}
}*root;

int qry(int a, int b){
	int res= 0 ;
	for(;head[a] != head[b]; b = up[head[b]]){
		if(dep[head[a]] > dep[head[b]])swap(a, b);
		res |= root->qry(S[head[b]], S[b]);
	}
	if(dep[a] > dep[b])swap(a, b);
	res |= root->qry(S[a], S[b]);
	return res;
}

void solve(){
	cin >> n >> c >> t >> q;
	for(int i=0;i<(1<<c);i++)ans[i] = stuf[i] = t + 1;
	for(int i=1;i<n;i++){
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	dfs(0, -1, 1);
	dfs2(0, -1, 0);
	root = new node(0, n-1);
	for(int i=0;i<n;i++){
		int x; cin >> x;
		int bm = 0;
		while(x--){
			int y; cin >> y;
			bm |= (1 << y);
		}
		root->upd(S[i], bm);
	}
	for(int i=0;i<t;i++){
		int x; cin >> x;
		int bm = 0;
		while(x--){
			int y; cin >> y;
			bm ^= (1 << y);
		}
		stuf[bm] = min(stuf[bm], i);
	}
	for(int i=0;i<(1<<c);i++){
		ans[i] = stuf[i];
		for(int j=0;j<c;j++){
			if(i >> j & 1){
				ans[i] = min(ans[i], ans[i ^ (1 << j)]);
			}
		}
	}
	while(q--){
		int tt, x, y; cin >> tt >> x >> y;
		if(tt == 0){
			int bm = qry(x, y);
			cout << (ans[bm] >= t ? -1 : ans[bm]) << '\n';
		}
		else{
			root->upd(S[x], (1 << y));
		}
	}
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	//cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		// cout << "Case #" << tc1 << ": ";
		solve();
	}
}
