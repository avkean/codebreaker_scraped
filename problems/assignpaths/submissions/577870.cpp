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
#define iloop_(m, h, g) for (auto i = m; i != h; i += g)
#define jloop_(m, h, g) for (auto j = m; j != h; j += g)
#define kloop_(m, h, g) for (auto k = m; k != h; k += g)
#define lloop_(m, h, g) for (auto l = m; l != h; l += g)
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
ll n, lb = 0, ub = INF, mid, extra[100005];
vector<ll> adj[100005];
bool can;
void dfs(ll nd, ll pr) {
	multiset<ll> ms;
	for (auto it : adj[nd]) {
		if (it == pr) continue;
		dfs(it, nd);
		if (!can) return;
		ms.insert(extra[it] + 1);
	}
	ll nsd = -1;
	if (ms.size() == 0) {extra[nd] = 0; return;}
	while (ms.size() > 2) {
		if (*ms.begin() >= mid) {ms.erase(ms.begin()); continue;}
		auto it = ms.lower_bound(mid - *ms.begin());
		if (it == ms.begin()) it++;
		if (it == ms.end()) {
			if (nsd != -1) {can = 0; return;}
			nsd = *ms.begin();
			ms.erase(ms.begin());
			continue;
		}
		ms.erase(it);
		ms.erase(ms.begin());
	}
	// screw this casebash
	if (nd == 0 && nsd != -1) can = 0;
	if (nd == 0 && ms.size() == 1 && *ms.begin() < mid) can = 0;
	if (nsd != -1 && ms.size() == 1 && *ms.begin() < mid) can = 0;
	if (ms.size() == 2 && *ms.begin() + *(++ms.begin()) < mid) can = 0;
	if (nsd == -1 && ms.size() == 1) extra[nd] = *ms.begin();
	if (nsd == -1 && ms.size() == 2 && *(++ms.begin()) < mid) extra[nd] = 0;
	if (nsd == -1 && ms.size() == 2 && *(++ms.begin()) >= mid && *ms.begin() < mid) extra[nd] = *ms.begin();
	if (nsd == -1 && ms.size() == 2 && *ms.begin() >= mid) extra[nd] = *(++ms.begin());
	if (nsd != -1) extra[nd] = nsd;
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	ll t1, t2;
	iloop(1, n) {
		cin >> t1 >> t2;
		t1--, t2--;
		adj[t1].push_back(t2);
		adj[t2].push_back(t1);
	}
	while (lb < ub) {
		mid = (lb + ub + 1) >> 1;
		can = 1;
		//cout << mid << ":\n";
		dfs(0, -1);
		//cout << "end " << can << "\n";
		if (can) lb = mid;
		else ub = mid - 1;
	}
	cout << lb;
}

