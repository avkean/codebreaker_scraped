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
struct node {
	ll s, e, m, lazy = 0;
	pll v;
	node *l, *r;
	node (ll S, ll E) {
		s = S, e = E, m = (S+E)>>1;
		v = {s, 1};
		if (s == e) return;
		l = new node(s, m);
		r = new node(m+1, e);
	}
	void prop() {
		v.first += lazy;
		if (s != e) {
			l->lazy += lazy;
			r->lazy += lazy;
		}
		lazy = 0;
	}
	void upd(ll S, ll E, ll V) {
		prop();
		if (s == S && e == E) {lazy += V; return;}
		if (E <= m) l->upd(S, E, V);
		else if (S > m) r->upd(S, E, V);
		else l->upd(S, m, V), r->upd(m+1, E, V);
		l->prop();
		r->prop();
		if ((l->v).first == (r->v).first) v = {(l->v).first, (l->v).second + (r->v).second};
		else v = min(l->v, r->v);
	}
	pll qu(ll S, ll E) {
		prop();
		if (s == S && e == E) return v;
		if (E <= m) return l->qu(S, E);
		else if (S > m) return r->qu(S, E);
		pll t1 = l->qu(S, m), t2 = r->qu(m+1, E);
		if (t1.first == t2.first) return {t1.first, t1.second + t2.second};
		return min(t1, t2);
	}
};
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	ll n;
	cin >> n;
	ll a[n];
	iloop(0, n) cin >> a[i];
	vll mono, mono2;
	ll prv, cans = 0;
	node root = node(0, n-1);
	iloop(0, n) {
		while (mono.size() && a[mono.back()] > a[i]) {
			prv = mono.back();
			mono.pop_back();
			root.upd((mono.size() ? mono.back() + 1 : 0), prv, a[prv] - a[i]);
		}
		mono.push_back(i);
		while (mono2.size() && a[mono2.back()] < a[i]) {
			prv = mono2.back();
			mono2.pop_back();
			root.upd((mono2.size() ? mono2.back() + 1 : 0), prv, a[i] - a[prv]);
		}
		mono2.push_back(i);
		pll tmp = root.qu(0, i);
		if (tmp.first == i) cans += tmp.second;
	}
	cout << cans;
}
