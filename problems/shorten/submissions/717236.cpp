#include <bits/stdc++.h>

using namespace std;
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
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
//ll mod = 998244353;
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
    ll dist(int u, int v) {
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


int main() {
    ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n, k; 
	cin >> n >> k;
	
	vector<pii> edges;
	vector<vector<int>> adj(n);
	rep(i, 0, n - 1) {
		int u, v; 
		cin >> u >> v;
		u--; v--;
		edges.emplace_back(u, v);
		adj[u].pb(v);
		adj[v].pb(u);
	}
	
	auto find = [&](int u, int d) {
		HLD t(n);
		for(auto [a, b] : edges) {
			t.add_edge(a, b);
		}
		t.work(u);
		int cnt = 0;
		rep(i, 0, n) {
			if(t.dep[i] > d) cnt++;
		}
		return cnt;
	};
	
	if (k % 2 == 0) {
		int ans = n;
		rep(i, 0, n) {
			ans = min(ans, find(i, k / 2));
		}
		cout << ans;
		return 0;
	}
	
	auto check = [&](int u, int v) {
		vector<int> d(n, -1);
		d[u] = 0;
		d[v] = 0;
		queue<int> q;
		q.push(u);
		q.push(v);
		
		while(!q.empty()) {
			int x = q.front();
			q.pop();
			for(auto y : adj[x]) {
				if(d[y] != -1) continue;
				d[y] = d[x] + 1;
				q.push(y);
			}
		}
		int cnt = 0;
		rep(i, 0, n) {
			if(d[i] > k / 2) {
				cnt++;
			}
		}
		return cnt;
	};
	
	int ans = n;
	for(auto [u, v] : edges) {
		ans = min(ans, check(u, v));
	}
	cout << ans;
	
	
}

/*
7
2 7
5 2
6 1
1 4
4 5
7 3




*/