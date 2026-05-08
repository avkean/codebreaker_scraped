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
	ll n;
	cin >> n;
	pll a[n];
	set<pll> st;
	iloop(0, n) {
		cin >> a[i].first >> a[i].second;
		st.insert({a[i].second, a[i].first});
	}
	ll q;
	cin >> q;
	pair<pll, ll> b[q];
	iloop(0, q) {cin >> b[i].first.first >> b[i].first.second; b[i].second = i;}
	sort(a, a+n);
	sort(b, b+q);
	ll ans[q];
	memset(ans, 0, sizeof(ans));
	ll cs = 0, ts = 0, cptr = 0;
	iloop(0, n) ts += a[i].first;
	iloop(0, q) {
		while (cptr < n && a[cptr].first <= b[i].first.first) {
			cs += a[cptr].first;
			ts -= a[cptr].first;
			cptr++;
		}
		ans[b[i].second] += cptr * b[i].first.first - cs + ts - (n - cptr) * b[i].first.first;
	}
	iloop(0, n) swap(a[i].first, a[i].second);
	iloop(0, q) swap(b[i].first.first, b[i].first.second);
	sort(a, a+n);
	sort(b, b+q);
	cs = 0, ts = 0, cptr = 0;
	iloop(0, n) ts += a[i].first;
	iloop(0, q) {
		while (cptr < n && a[cptr].first <= b[i].first.first) {
			cs += a[cptr].first;
			ts -= a[cptr].first;
			cptr++;
		}
		ans[b[i].second] += cptr * b[i].first.first - cs + ts - (n - cptr) * b[i].first.first;
		if (st.find(b[i].first) != st.end()) ans[b[i].second] = -1;
	}
	iloop(0, q) {
		if (ans[i] == -1) cout << "Cannot build here.\n";
		else cout << ans[i] << "\n";
	}
}
