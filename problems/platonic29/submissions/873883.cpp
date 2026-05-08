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

	int n, m;
	cin >> n >> m;

	vector<vector<int>> adj(n);
	rep(i, 0, m) {
		int u, v;
		cin >> u >> v;
		u--; v--;
		adj[u].pb(v);
	}

	vector<int> vis(n), ord;
	bool cycle = false;

	auto dfs = [&](auto self, int u) -> void {
		vis[u] = 1;
		for (auto v: adj[u]) {
			if (vis[v] == 0) {
				self(self, v);
				if (cycle) return;
			} else if (vis[v] == 1) {
				cycle = true;
				return;
			}
		}
		vis[u] = 2;
		ord.push_back(u);
	};

	rep(i, 0, n) {
		if (!vis[i]) {
			dfs(dfs, i);
			if (cycle) {
				cout << "IMPOSSIBLE";
				return 0;
			}
		}
	}

	reverse(all(ord));

	rep(i, 0, n) {
		cout << ord[i] + 1 << " ";
	}
	

}
/*


*/