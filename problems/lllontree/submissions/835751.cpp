#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)


typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

struct HLD {
    int n, cur;
    vector<int> siz, top, dep, parent, in, out, seq;
    vector<vector<int>> adj;
    
    HLD(int n) : n(n), siz(n), top(n), dep(n), parent(n, -1), in(n), out(n), seq(n), adj(n), cur(0) {}
    void add_edge(int u, int v) {
        adj[u].pb(v); adj[v].pb(u);
    }
    void work(int root = 0) {
        top[root] = root; dep[root] = 0;
        parent[root] = -1;
        dfs1(root); dfs2(root);
    }
    void dfs1(int u) {
        if (parent[u] != -1)  adj[u].erase(find(all(adj[u]), parent[u]));
        siz[u] = 1;
        for (auto &v : adj[u]) {
            parent[v] = u;
            dep[v] = dep[u] + 1;
            dfs1(v);
            siz[u] += siz[v];
            if (siz[v] > siz[adj[u][0]]) swap(v, adj[u][0]);
        }
    }
    void dfs2(int u) {
        in[u] = cur++;
        seq[in[u]] = u;
        for (auto v : adj[u]) {
            top[v] = v == adj[u][0] ? top[u] : v;
            dfs2(v);
        }
        out[u] = cur - 1;
    }
    int lca(int u, int v) {
        while (top[u] != top[v]) {
            if (dep[top[u]] > dep[top[v]]) u = parent[top[u]];
			else v = parent[top[v]];
        }
        return dep[u] < dep[v] ? u : v;
    }
    int dist(int u, int v) {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }
    int jump(int u, int k) {
        if (dep[u] < k) return -1;
        int d = dep[u] - k;
        while (dep[top[u]] > d) u = parent[top[u]];
        return seq[in[u] - dep[u] + d];
    }
    //is u ancestor of v
    bool isanc(int u, int v) {
        return in[u] <= in[v] && out[u] >= out[v];
    }
    // child of u that is ancestor of v
    int rootedChild(int u, int v) {
        if (u == v) return u;
        if (!isanc(u, v)) return parent[u];
        auto it = upper_bound(all(adj[u]), v, [&](int x, int y) {
            return in[x] < in[y];
        }) - 1;
        return *it;
    }
    //size of subtree of v when rooted at u
    int rootedSize(int u, int v) {
        if (u == v) return n;
        if (!isanc(v, u)) return siz[v];
        return n - siz[rootedChild(v, u)];
    }
    
    int rootedLca(int a, int b, int c) {
        return lca(a, b) ^ lca(b, c) ^ lca(c, a);
    }
};

struct node{
	int s,e,m,v;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2; v = 0;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
	}
	
	void up(int x, int nv){
		if(s == e) {v = nv; return;}
		if(x > m) r->up(x, nv);
		if(x <= m) l->up(x, nv);
		v = max(l->v, r->v);
	}
	
	int rmq(int x, int y){
		if (s == x && e == y) return v;
		if (x > m) return r->rmq(x, y);
		if (y <= m) return l->rmq(x, y);
		return max(l->rmq(x, m), r->rmq(m + 1, y));
	}
	
} *root;

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n;
	cin >> n;

	vector<pii> a;
	rep(i, 0, n) {
		int x; cin >> x;
		a.emplace_back(x, i);
	}
	sort(all(a));

	HLD g(n);
	rep(i, 0, n - 1) {
		int u, v;
		cin >> u >> v;
		u--; v--;
		g.add_edge(u, v);
	}
	g.work();

	root = new node(0, n);

	auto calc = [&](int u) {
		int mx = 0;
		while (u != -1) {
			int p = g.top[u];
			mx = max(mx, root->rmq(g.in[p], g.in[u]));
			u = g.parent[p];
		}
		return mx;
	};

	vector<ll> ans(n, 1);
	ll topx = 0;
	vector<pll> upd;
	for (auto [x, i] : a) {
		if (x > topx) {
			for (auto [y, z] : upd) {
				root->up(y, z);
			}
			upd.clear();
			topx = x;
		}

		ll best = calc(i);
		ans[i] = max(ans[i], best + 1);
		upd.emplace_back(g.in[i], ans[i]);
	}

	auto dfs = [&](auto self, int u, int p) -> void{
		if (p >= 0) {
			ans[u] = max(ans[u], ans[p]);
		}
		for (auto v: g.adj[u]) {
			self(self, v ,u);
		}
	};
	dfs(dfs, 0, -1);

	for (auto i : ans) cout << i << nl;

}
/*

*/