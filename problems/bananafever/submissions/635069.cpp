#include <bits//stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef tree<long long, null_type, less<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_set;
typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_multiset;
#define ll long long
#define ld long double
#define iloop(m, h) for (ll i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define lloop(m, h) for (auto l = m; l != h; l += (m < h ? 1 : -1))
#define iloop_(m, h, g) for (auto i = m; i < h; i += g)
#define jloop_(m, h, g) for (auto j = m; j < h; j += g)
#define kloop_(m, h, g) for (auto k = m; k < h; k += g)
#define lloop_(m, h, g) for (auto l = m; l < h; l += g)
#define getchar_unlocked _getchar_nolock // comment before submission
#define pll pair<ll, ll>
#define plll pair<ll, pll>
#define pllll pair<pll, pll>
#define vll vector<ll>
#define qll queue<ll>
#define dll deque<ll>
#define pqll priority_queue<ll>
#define gll greater<ll>
#define INF 1000000000000000
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
ll n, a[1000005];
vector<ll> adj[1000005];
ll memo[1000005][2];
bool active[1000005];
vector<ll> res;
ll dp(ll nd, ll pr, bool p) {
	if (memo[nd][p] != -1) return memo[nd][p];
	ll cs = 0, cs2 = 0;
	if (p) cs2 += a[nd];
	for (auto it : adj[nd]) if (it != pr) {
		cs += dp(it, nd, 1);
		if (p) cs2 += dp(it, nd, 0);
	}
	if (p) active[nd] = (cs < cs2);
	return memo[nd][p] = max(cs, cs2);
}
void dfs(ll nd, ll pr, bool p) {
	if (p && active[nd]) {
		res.push_back(nd);
		for (auto it : adj[nd]) if (it != pr) dfs(it, nd, 0);
		return;
	}
	for (auto it : adj[nd]) if (it != pr) dfs(it, nd, 1);
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	memset(memo, -1, sizeof(memo));
	cin >> n;
	ll t1, t2;
	iloop(1, n) {
		cin >> t1 >> t2;
		adj[t1].push_back(t2);
		adj[t2].push_back(t1);
	}
	iloop(0, n) cin >> a[i];
	cout << dp(0, -1, 1) << "\n";
	dfs(0, -1, 1);
	cout << res.size() << "\n";
	for (auto it : res) cout << it << " ";
}
