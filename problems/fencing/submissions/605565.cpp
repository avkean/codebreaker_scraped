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
	ll s, e, m, v = -1;
	node *l, *r;
	node (ll S, ll E) {
		s = S, e = E, m = (S+E)>>1;
		if (s == e) return;
		l = new node(s, m);
		r = new node(m+1, e);
	}
	void upd(ll X, ll V) {
		if (s == e) {v = V; return;}
		if (X <= m) l->upd(X, V);
		else r->upd(X, V);
		v = min(l->v, r->v);
	}
	ll qu(ll S, ll E) {
		if (s == S && e == E) return v;
		if (E <= m) return l->qu(S, E);
		if (S > m) return r->qu(S, E);
		return min(l->qu(S, m), r->qu(m+1, E));
	}
};
bool cmp(pair<pair<pll, pll>, ll> x, pair<pair<pll, pll>, ll> y) {
	return x.first.first.second < y.first.first.second;
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	ll n, m, t, q;
	cin >> n >> m >> t >> q;
	vector<ll> r0[m], r1[n];
	ll t1, t2, t3;
	iloop(0, t) {
		cin >> t1 >> t2 >> t3;
		t1--, t2--;
		if (t3) r1[t1].push_back(t2);
		else r0[t2].push_back(t1);
	}
	pair<pair<pll, pll>, ll> qu[q];
	bool can[q];
	iloop(0, q) {
		cin >> qu[i].first.first.first >> qu[i].first.first.second >> qu[i].first.second.first >> qu[i].first.second.second;
		qu[i].first.first.first--, qu[i].first.first.second--, qu[i].first.second.first--, qu[i].first.second.second--;
		qu[i].second = i;
	}
	sort(qu, qu + q, cmp);
	memset(can, 0, sizeof(can));
	node root = node(0, m-1);
	ll cptr = 0;
	iloop(0, n) {
		for (auto it : r1[i]) root.upd(it, i);
		while (cptr < q && qu[cptr].first.first.second == i) can[qu[cptr].second] |= root.qu(qu[cptr].first.second.first, qu[cptr].first.second.second) >= qu[cptr].first.first.first, cptr++;
	}
	iloop(0, q) swap(qu[i].first.first, qu[i].first.second);
	sort(qu, qu + q, cmp);
	root = node(0, n-1);
	cptr = 0;
	iloop(0, m) {
		for (auto it : r0[i]) root.upd(it, i);
		while (cptr < q && qu[cptr].first.first.second == i) can[qu[cptr].second] |= root.qu(qu[cptr].first.second.first, qu[cptr].first.second.second) >= qu[cptr].first.first.first, cptr++;
	}
	iloop(0, q) cout << (can[i] ? "Yes\n" : "No\n");
}
