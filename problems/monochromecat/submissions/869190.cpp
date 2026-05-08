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
// ll mod = 1e9 + 7;
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n; cin >> n;
	vector<vector<int>> temp(n);
	rep(i, 0, n - 1) {
		int u, v;
		cin >> u >> v;
		u--; v--;
		temp[u].pb(v);
		temp[v].pb(u);
	}

	string c;
	cin >> c;

	//prune black leaves
	vector<int> deg(n), alive(n, 1);
	queue<int> q;
	rep(i, 0, n) deg[i] = sz(temp[i]);
	rep(i, 0, n) {
		if (deg[i] <= 1 && c[i] == 'B') q.push(i);
	}

	while (!q.empty()) {
		int u = q.front();
		q.pop();
		if (!alive[u] || c[u] != 'B' || deg[u] > 1) continue;

		alive[u] = 0;
		for (auto v: temp[u]) {
			if (!alive[v]) continue;
			deg[v]--;
			if (deg[v] <= 1 && c[v] == 'B') {
				q.push(v);
			}
		}
	}

	vector<int> nodes;
	vector<vector<int>> adj(n);
	fill(all(deg), 0);
	rep(i, 0, n) {
		if (alive[i]) {
			nodes.pb(i);
			for (auto v : temp[i]) {
				if (alive[v]) {
					deg[i]++;
					adj[i].pb(v);
				}
			}
		}
	}
	if (nodes.empty()) {
		cout << 0; return 0;
	}
	int e = sz(nodes) - 1;

	vector<int> bad(n);
	for(int u : nodes) {
		int need = (c[u] == 'W' ? 1 : 0);
		bad[u] = (need + deg[u]) % 2;
	} 
	int tot = accumulate(all(bad), 0);

	int root = nodes[0];
	vector<int> dp(n); //max bad-count on downward path from v, incl v
	auto dfs1 = [&](auto self, int u, int p) -> void { 
		int mx = 0;
		for (auto v: adj[u]) {
			if (v == p) continue;
			self(self, v, u);
			mx = max(mx, dp[v]);
		}
		dp[u] = bad[u] + mx;
	};
	dfs1(dfs1, root, -1);

	vector<int> out(n);
	auto dfs2 = [&](auto self, int u, int p) -> void{
        int mx1 = 0, mx2 = 0, id = -1;

        for (auto v : adj[u]) {
            if (v == p) continue;
            if (dp[v] > mx1) {
                mx2 = mx1;
                mx1 = dp[v];
                id = v;
            } else if (dp[v] > mx2) {
                mx2 = dp[v];
            }
        }

        for (auto v : adj[u]) {
			if (v == p) continue;
            int sib = (v == id ? mx2 : mx1);
            out[v] = bad[u] + max(out[u], sib);
            self(self, v, u);
        }
    };
    dfs2(dfs2, root, -1);

	int best = 0;
	auto dfs3 = [&](auto self, int u, int p) -> void {
        int cur = out[u];
        for (int v : adj[u]) {
			if (v == p) continue;
            cur = max(cur, dp[v]);
            self(self, v, u);
        }
        best = max(best, cur);
    };
    dfs3(dfs3, root, -1);

    cout << 2 * e + tot - 2 * best;

}
/*


*/