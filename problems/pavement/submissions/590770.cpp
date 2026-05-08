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
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	ll n, m, t, cmi = 1;
	cin >> n >> m >> t;
	pll a[m], b[t];
	iloop(0, m) {cin >> a[i].first >> a[i].second; cmi = max(cmi, a[i].second - a[i].first + 1); a[i].first--, a[i].second--;}
	iloop(0, t) {cin >> b[i].first >> b[i].second; b[i].first--, b[i].second--;}
	if (m) sort(a, a+m);
	if (t) sort(b, b+t);
	priority_queue<ll, vector<ll>, greater<ll>> pq, pq2;
	ll ptr = 0, ptr2 = 0, prv = 0;
	ll ns = 0, nd = 0, ans[n];
	iloop(0, n) {
		if (nd && ns) {cout << -1; return 0;}
		if (nd) {
			prv++;
			prv %= cmi;
			ans[i] = prv;
		}
		else {
			ans[i] = prv;
		}
		while (ptr != m && a[ptr].first == i) {
			nd++;
			pq.push(a[ptr].second);
			ptr++;
		}
		while (ptr2 != t && b[ptr2].first == i) {
			ns++;
			pq2.push(b[ptr2].second);
			ptr2++;
		}
		while (pq.size() && pq.top() == i) {
			nd--;
			pq.pop();
		}
		while (pq2.size() && pq2.top() == i) {
			ns--;
			pq2.pop();
		}
	}
	iloop(0, n) cout << ans[i] + 1 << " ";
}
