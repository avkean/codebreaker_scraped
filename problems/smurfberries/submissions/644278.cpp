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
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	ll n, m, t;
	cin >> n >> m >> t >> t;
	ll a[n], b[m];
	pll c[m];
	iloop(0, n) cin >> a[i];
	iloop(0, m) cin >> b[i];
	iloop(0, m) c[i] = {INF, 0};
	ll cptr = 0, tad;
	iloop(0, n) {
		while (cptr < m-1 && abs(a[i] - b[cptr]) > abs(a[i] - b[cptr+1])) cptr++;
		if (cptr == m-1 || abs(a[i] - b[cptr]) < abs(a[i] - b[cptr+1])) tad = cptr;
		else if (c[cptr].first != INF && c[cptr].first != abs(a[i] - b[cptr])) tad = cptr + 1;
		else tad = cptr;
		ll res = abs(a[i] - b[tad]);
		if (c[tad].first > res) c[tad] = {res, 1};
		else if (c[tad].first == res) c[tad].second++;
	}
	ll cans = 0;
	iloop(0, m) cans += c[i].second;
	cout << n - cans;
}
