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
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

struct node{
	ll s, e, m, v = inf, lazy = 0;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e)/2;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1,e);
		}
	}
	
    void point_set(int x, ll nv) {
        if (s == e) {
            v = nv;
            lazy = 0;
            return;
        }
        push();
        if (x <= m) l->point_set(x, nv);
        else r->point_set(x, nv);
        v = min(l->v, r->v);
    }
    void apply(ll nv) {
        v = min(inf, v + nv);
        lazy = min(inf, lazy + nv);
    }

	void range_add(ll x, ll y, ll nv){
		if(s == x && e == y) {
			apply(nv);
			return;
		} 
        push();
		if(x > m) r->range_add(x, y ,nv);
		else if(y <= m) l->range_add(x, y, nv);
		else l->range_add(x, m, nv), r->range_add(m + 1, y, nv);
		v = min(l->v, r->v);
	}
	
	void push(){
		if(lazy == 0 || s == e) return;
        r->apply(lazy);
        l->apply(lazy);
        lazy = 0;
		return;
	}
	
	ll qry(ll x, ll y){     //range min
        push();
        if (x == s && y == e) {
            return v;
        }
        if (y <= m) return l->qry(x, y);
        else if (x >= m + 1) return r->qry(x, y);
        else return min(l->qry(x, m), r->qry(m + 1, y));
	}
	
} *root;

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> adj(n);
    rep(i, 0, n - 1) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    vector<ti> w;
    vector<vector<int>> wstart(n), wend(n);
    rep(i, 0, m) {
        int u, v;
        ll c;
        cin >> u >> v >> c;
        u--; v--;
        w.emplace_back(u, v, c);
        wstart[u].pb(i);
        wend[v].pb(i);
    }

    vector<int> st(n), en(n), wid(m, -1);
    int timer = 0;

    auto dfs1 = [&](auto self, int u, int p) -> void{
        st[u] = timer;
        for (auto j: wstart[u]) {
            wid[j] = timer++;
        }
        for (auto v: adj[u]) {
            if (v == p) continue;
            self(self, v, u);
        }
        en[u] = timer - 1;
    };
    dfs1(dfs1, 0, -1);

    vector<ll> dp(n, inf);
    root = new node(0, m - 1);

    auto dfs2 = [&](auto self, int u, int p) -> ll{
        ll all = 0; //sum of dp of all child

        for(auto v: adj[u]) {
            if (v == p) continue;
            ll val = self(self, v, u);
            all = min(inf, all + val);
        }

        if (u == 0) {
            dp[u] = all;
            return dp[u];
        }

        for (auto id: wstart[u]) {
            ll c = get<2>(w[id]);
            root->point_set(wid[id], min(inf, c + all));
        }
        for (auto id: wend[u]) {
            root->point_set(wid[id], inf);
        }

        for(auto v: adj[u]) {
            if (v == p) continue;
            if (st[v] <= en[v] && all < inf && dp[v] < inf) {
                ll add = all - dp[v];
                root->range_add(st[v], en[v], add);
            }
        }

        if (st[u] > en[u]) dp[u] = inf;
        else dp[u] = root->qry(st[u], en[u]);
		
		if (u != 0 && dp[u] >= inf) {
			cout << -1 << nl;
			exit(0);
		}

        return dp[u];
    };

    ll ans = dfs2(dfs2, 0, -1);
    if (ans >= inf) ans = -1;
    cout << ans << nl;

}
/*


*/