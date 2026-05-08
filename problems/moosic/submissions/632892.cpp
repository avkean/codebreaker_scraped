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
	cin >> n >> m >> t;
	ll a[n], b[n];
	iloop(0, n) cin >> a[i];
	iloop(0, n) cin >> b[i];
	multiset<ll> l, r;
	ll lptr = 0, cs = 0, ct = 0, cans = 0;
	iloop(0, n) {
		cs += a[i];
		ct += (b[i]+1)/2;
		r.insert(b[i]);
		if ((ll)r.size() > m) {
			ct -= (*r.begin()+1)/ 2;
			ct += *r.begin();
			l.insert(*r.begin());
			r.erase(r.begin());
		}
		while (ct > t) {
			cs -= a[lptr];
			if (l.find(b[lptr]) != l.end()) {
				l.erase(l.find(b[lptr]));
				ct -= b[lptr];
			}
			else {
				r.erase(r.find(b[lptr]));
				ct -= (b[lptr]+1) / 2;
				if (l.size()) {
					auto it = --(l.end());
					ct -= *it;
					ct += (*it+1) / 2;
					r.insert(*it);
					l.erase(it);
				}
			}
			lptr++;
		}
		/*cout << i << " " << lptr << "\n";
		for (auto it : l) cout << it << ",";
		cout << "\n";
		for (auto it : r) cout << it << ",";
		cout << "\n";*/
		cans = max(cans, cs);
	}
	cout << cans;
}
