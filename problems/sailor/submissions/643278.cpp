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
ll n, m, par[100005], cnt[100005];
vector<ll> adj[100005], adj2[100005];
bool vis[100005], in[100005];
stack<ll> st;
void dfs(ll nd) {
	vis[nd] = 1;
	for (auto it : adj[nd]) if (!vis[it]) dfs(it);
	st.push(nd);
}
void dfs2(ll nd, ll pr) {
	cnt[pr]++;
	vis[nd] = 1;
	par[nd] = pr;
	for (auto it : adj2[nd]) if (!vis[it]) dfs2(it, pr);
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> m;
	ll t1, t2;
	iloop(0, m) {
		cin >> t1 >> t2;
		t1--, t2--;
		adj2[t1].push_back(t2);
		adj[t2].push_back(t1);
	}
	iloop(0, n) if (!vis[i]) dfs(i);
	memset(vis, 0, sizeof(vis));
	while (st.size()) {
		ll t = st.top();
		st.pop();
		if (vis[t]) continue;
		dfs2(t, t);
	}
	ll cans = INF;
	iloop(0, n) for (auto it : adj[i]) if (par[it] != par[i]) in[par[it]] = 1;
	iloop(0, n) if (cnt[i] && !in[i]) cans = min(cans, cnt[i]);
	cout << cans;
}
