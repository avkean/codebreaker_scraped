#include <bits/stdc++.h>
using namespace std;

//#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

struct node{
	int s, e, m, val;
	node *l, *r;
	node(int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1;
		l = r = nullptr; val = 0;
	}
	void mc(){
		if(s == e || l != nullptr)return;
		l = new node(s, m); r = new node(m+1, e);
	}
	void upd(int p, int v){
		//if(p == 0 && v == 3)cerr << s << ' ' << e << "UPDATE\n";
		if(s == e){
			val += v;
		}
		else{
			mc();
			if(p <= m)l->upd(p, v);
			else r->upd(p, v);
			val = l->val + r->val;
			//if(p == 0 && v == 3)cerr << s << ' ' << e << ' ' << val << '\n';
		}
	}
	int qry(int a, int b){
		//if(a == 1 && b == 1)cout << s << ' ' << e << ' ' << val << '\n';
		if(a == s && b == e)return val;
		mc();
		if(b <= m)return l->qry(a, b);
		if(a > m)return r->qry(a, b);
		return l->qry(a, m) + r->qry(m+1, b);
	}
	
	void dbg(){
		cout << s << ' ' << e << ' ' << val << '\n';
		if(l != nullptr)l->dbg(), r->dbg();
	}
}*root[100005], *root2[100005];

vector <int> ft[200005];
void upd(int i, int p, int v){
	p++;
	for(;p < (int)ft[i].size(); p += (p & -p))ft[i][p] += v;
}

int qry(int i, int p){
	p = min(p, (int)ft[i].size() - 2);
	//assert(p + 1 < (int)ft[i].size());
	p++;
	int res = 0;
	for(;p;p-=(p & -p))res += ft[i][p];
	return res;
}

vector <int> adj[100005];
int n, m, q, sz[100050], A[100005], up[100005], dist[20][100005], block[100005];
int lim;
void init(int x, int par){
	sz[x] = 1;
	for(auto i : adj[x])if(!block[i] && i != par)init(i, x), sz[x] += sz[i];
}

int find_cent(int x, int par){
	for(auto i : adj[x])if(!block[i] && i != par && sz[i] * 2 > lim)return find_cent(i, x);
	return x;
}
int tmm = 1, mx;
void make_dist(int lvl, int x, int par, int cur){
	//S[lvl][x] = tmm++;
	mx = max(mx, dist[lvl - 1][x]);
	dist[lvl][x] = cur;
	for(auto i : adj[x])if(i != par && !block[i])make_dist(lvl, i, x, cur + 1);
	//E[lvl][x] = tmm - 1;
}
int rt;
void build_tree(int x, int par, int lvl, int prv){
	assert(lvl < 20);
	init(x, par);
	lim = sz[x];
	int cent = find_cent(x, par);
	ft[cent].resize(sz[x] + 2);
	mx = 0;
	make_dist(lvl, cent, -1, 0);
	if(prv != -1)ft[cent + n].resize(mx + 2);
	block[cent] = 1;
	up[cent] = prv;
	for(auto i : adj[cent])if(!block[i])build_tree(i, cent, lvl + 1, cent);
}


void solve(){
	cin >> n >> q;
	for(int i = 1; i <= n; i++)cin >> A[i];
	for(int i = 1; i < n; i++){
		int a, b; cin >> a >> b;
		adj[a].push_back(b); adj[b].push_back(a);
	}
	build_tree(1, -1, 1, -1);
	//for(int i = 1; i <= n; i++)cerr << up[i] << ' ';
	//cerr << '\n';
	//for(int i = 1; i <= n; i++)root[i] = new node(0, n), root2[i] = new node(0, n);
	//cerr << "ok\n";
	//for(int i = 1; i <= n * 2; i++)cout << ft[i].size() << ' ';
	//cout << '\n';
	for(int i = 1; i <= n; i++){
		int cur = i;
		int lvl = 1;
		while(dist[lvl][i])lvl++;
		//cerr << lvl << '\n';
		while(cur != -1){
			//cerr << cur << ' ' << A[i] << '\n';
			//root[cur]->upd(dist[lvl][i], A[i]);
			upd(cur, dist[lvl][i], A[i]);
			
			//if(lvl > 1)root2[cur]->upd(dist[lvl - 1][i], A[i]);
			if(lvl > 1)upd(cur + n, dist[lvl - 1][i], A[i]);
			lvl--;
			cur = up[cur];
		}
		//cerr << i << '\n';
	}
	//for(int i = 1; i <= n; i++)cout << qry(i, sz[i]) << ' ';
	//cout << '\n';
	//root[2]->dbg();
	//cout << root[2]->qry(1, 1) << '\n';
	//return;
	//cerr << "ok\n";
	int lstans = 0;
	while(q--){
		int t, a, b; cin >> t >> a >> b;
		a ^= lstans; b ^= lstans;
		assert(a <= n && a >= 1);
		if(t == 0){
			int ans = 0;
			int cur = a, lvl = 1, prv = cur;
			while(dist[lvl][a])lvl++;
			while(cur != -1){
				if(b >= dist[lvl][a]){
					//ans += root[cur]->qry(0, min(n, b - dist[lvl][a]));
					ans += qry(cur, b - dist[lvl][a]);
				//cerr << cur << ' ' << ans << '\n';
					if(prv != cur)ans -= qry(prv + n, b - dist[lvl][a]);
					//if(prv != cur && b - dist[lvl][a] >= 0)ans -= root2[prv]->qry(0, min(n, b - dist[lvl][a]));
				
				}
				//cerr << ans << ' ' << cur << ' ' << root[cur]->val << '\n';
				lvl--;
				prv = cur;
				cur = up[cur];
			}
			//cerr << ans << ' ';
			cout << ans << '\n';
			lstans = ans;
		}
		else{
			int cur = a, lvl = 1;
			while(dist[lvl][a])lvl++;
			while(cur != -1){
				//root[cur]->upd(dist[lvl][a], b - A[a]);
				
				//if(lvl > 1)root2[cur]->upd(dist[lvl - 1][a], b - A[a]);
				upd(cur, dist[lvl][a], b - A[a]);
				if(lvl > 1)upd(cur + n, dist[lvl - 1][a], b - A[a]);
				lvl--;
				cur = up[cur];
			}
			A[a] = b;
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
