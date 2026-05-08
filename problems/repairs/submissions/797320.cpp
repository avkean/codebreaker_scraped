#include <bits/stdc++.h>
using namespace std;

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
#define ti tuple<ll,ll,ll>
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
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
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
	ll s, e, m, v = 0, lazy = 0;
    bool has = 0; //boolean on whether has set or not
    ll lazyset = 0;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
	}

    void push() {
        if (has) {
            v = lazyset;
            if (s != e) {
                l->has = r->has = 1;
                l->lazyset = r->lazyset = lazyset;
                l->lazy = r->lazy = 0;
            }
            has = 0;
        }
        if (lazy != 0) {
            v += lazy;
            if (s != e) {
                if (l->has) l->lazyset += lazy;
                else l->lazy += lazy;
                if (r->has) r->lazyset += lazy;
                else r->lazy += lazy;
            }
            lazy = 0;
        }
    }
	
	void upset(ll x, ll y, ll nv){
        push();
		if(s == x && e == y) {
			has = 1;
            lazyset = nv;
            lazy = 0;
			return;
		} 
		if(x > m) r->upset(x, y, nv);
		else if(y <= m) l->upset(x, y, nv);
		else l->upset(x, m, nv), r->upset(m + 1, y, nv);
	}

    void upv(ll x, ll y, ll nv) {
        push();
        if (s == x && e == y) {
            if (has) lazyset += nv;
            else lazy += nv;
            return;
        }
        if (x > m) r->upv(x, y, nv);
        else if (y <= m) l->upv(x, y, nv);
        else l->upv(x, m, nv), r->upv(m + 1, y, nv);
    }
	
	ll qry(ll x){
		push();
		if (s == e) return v;
		if (x <= m) return l->qry(x);
		if (x > m) return r->qry(x);
	}
	
} 	*root;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

    int n, q;
    cin >> n >> q;

    root = new node(0, n - 1);

    HLD g(n);
    rep(i, 0, n - 1) {
        int u, v;
        cin >> u >> v;
        g.add_edge(u, v);
    }
    g.work();

    auto upd_chain = [&](int x, int p, ll z){
		while(g.top[x] != g.top[p]){
			int y = g.top[x];
			root->upv(g.in[y], g.in[x], z);
			x = g.parent[y];
		}
		if(g.dep[x] > g.dep[p]){
			root->upv(g.in[p] + 1, g.in[x], z);
		}
	};

    while (q--) {
        int a; cin >> a;
        if (a == 1) {
            ll u, v, nv;
            cin >> u >> v >> nv;

            int w = g.lca(u, v);
            upd_chain(u, w, nv);
            upd_chain(v, w, nv);
            root->upv(g.in[w], g.in[w], nv);
        }
        if (a == 2) {
            ll u, nv;
            cin >> u >> nv;

            root->upset(g.in[u], g.out[u], nv);
        }
        if (a == 3) {
            int x; 
            cin >> x;

            cout << root->qry(g.in[x]) << nl;
        }

    }


}

/*

*/