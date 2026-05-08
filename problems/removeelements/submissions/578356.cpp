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
ll n, q, a[400005];
struct node {
	ll s, e, m, v, lazy = 0;
	node *l, *r;
	node (ll S, ll E) {
		s = S, e = E, m = (S+E)>>1;
		if (s == e) {v = s - a[s]; return;}
		l = new node(s, m);
		r = new node(m+1, e);
		v = min(l->v, r->v);
	}
	void prop() {
		v += lazy;
		if (s != e) {
			l->lazy += lazy;
			r->lazy += lazy;
		}
		lazy = 0;
	}
	void upd(ll S, ll E, ll V) {
		if (S > E) return;
		prop();
		if (s == S && e == E) {lazy += V; return;}
		if (E <= m) l->upd(S, E, V);
		else if (S > m) r->upd(S, E, V);
		else {l->upd(S, m, V); r->upd(m+1, E, V);}
		l->prop();
		r->prop();
		v = min(l->v, r->v);
	}
	pll bsta(ll X) {
		prop();
		if (s == e) {
			if (v <= X) return {s, v};
			return {-1, -1};
		}
		r->prop();
		if (r->v <= X) return r->bsta(X);
		return l->bsta(X);
	}
};
struct node2 {
	ll s, e, m, v = 0;
	node2 *l, *r;
	node2 (ll S, ll E) {
		s = S, e = E, m = (S+E)>>1;
		if (s == e) return;
		l = new node2(s, m);
		r = new node2(m+1, e);
	}
	void upd(ll X, ll V) {
		if (s == e) {v += V; return;}
		if (X <= m) l->upd(X, V);
		else r->upd(X, V);
		v = l->v + r->v;
	}
	ll query(ll S, ll E) {
		if (s == S && e == E) return v;
		if (E <= m) return l->query(S, E);
		if (S > m) return r->query(S, E);
		return l->query(S, m) + r->query(m+1, E);
	}
};
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> q;
	iloop(0, n) {cin >> a[i]; a[i]--;}
	pair<pll, ll> qu[q];
	iloop(0, q) {cin >> qu[i].first.first >> qu[i].first.second; qu[i].first.second = n - qu[i].first.second - 1, qu[i].second = i;}
	sort(qu, qu + q);
	ll ans[q];
	node root = node(0, n-1);
	vector<ll> dorder;
	ll noit = 0;
	while (1) {
		pll tmp = root.bsta(0);
		if (tmp.first == -1 || tmp.second > 0) break;
		if (tmp.second < 0) {root.upd(tmp.first, tmp.first, 1e9); continue;}
		if (tmp.second == 0) {
			dorder.push_back(tmp.first);
			root.upd(tmp.first, tmp.first, 1e9);
			root.upd(tmp.first + 1, n-1, -1);
		}
	}
	node2 root2 = node2(0, n-1);
	ll cptr = q-1, rmin = INF;
	for (auto it : dorder) {
		rmin = min(rmin, it);
		while (cptr >= 0 && qu[cptr].first.first > rmin) {
			ans[qu[cptr].second] = root2.query(qu[cptr].first.first, qu[cptr].first.second);
			cptr--;
		}
		root2.upd(it, 1);
	}
	while (cptr >= 0) {
		ans[qu[cptr].second] = root2.query(qu[cptr].first.first, qu[cptr].first.second);
		cptr--;
	}
	iloop(0, q) cout << ans[i] << "\n";
}

