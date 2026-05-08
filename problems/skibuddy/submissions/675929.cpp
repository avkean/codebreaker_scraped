#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll N = 2e5 + 5;
const ll D = 19;
const ll S = (1 << D);

ll n, q, v[N];
vector<ll> adj[N];

ll sz[N], p[N], dep[N];
ll st[S], id[N], tp[N];

ll op(ll a, ll b) {
    return a+b;
}

void update(ll idx, ll val) {
	st[idx += n] = val;
	for (idx /= 2; idx; idx /= 2) st[idx] = op(st[2 * idx], st[2 * idx + 1]);
}

ll query(ll lo, ll hi) {
	ll ra = 0, rb = 0;
	for (lo += n, hi += n + 1; lo < hi; lo /= 2, hi /= 2) {
		if (lo & 1) ra = op(ra, st[lo++]);
		if (hi & 1) rb = op(rb, st[--hi]);
	}
	return op(ra, rb);
}

ll dfs_sz(ll cur, ll par) {
	sz[cur] = 1;
	p[cur] = par;
	for (ll chi : adj[cur]) {
		if (chi == par) continue;
		dep[chi] = dep[cur] + 1;
		p[chi] = cur;
		sz[cur] += dfs_sz(chi, cur);
	}
	return sz[cur];
}

ll ct = 1;

void dfs_hld(ll cur, ll par, ll top) {
	id[cur] = ct++;
	tp[cur] = top;
	update(id[cur], v[cur]);
	ll h_chi = -1, h_sz = -1;
	for (ll chi : adj[cur]) {
		if (chi == par) continue;
		if (sz[chi] > h_sz) {
			h_sz = sz[chi];
			h_chi = chi;
		}
	}
	if (h_chi == -1) return;
	dfs_hld(h_chi, cur, top);
	for (ll chi : adj[cur]) {
		if (chi == par || chi == h_chi) continue;
		dfs_hld(chi, cur, chi);
	}
}

ll path(ll x, ll y) {
	ll ret = 0;
	while (tp[x] != tp[y]) {
		if (dep[tp[x]] < dep[tp[y]]) swap(x, y);
		ret = op(ret, query(id[tp[x]], id[x]));
		x = p[tp[x]];
	}
	if (dep[x] > dep[y]) swap(x, y);
	ret = op(ret, query(id[x], id[y]));
	return ret;
}

/**
 * only can get samle tc correct with this leavy light decomp code
 * how to cahnge this code given in https://usaco.guide/plat/hld?lang=cpp#problems
*/
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
	cin >> n >> q;
	for (int i = 1; i <= n; i++) {cin >> v[i]; v[i]=abs(v[i]);}
	for (int i = 2; i <= n; i++) {
		int a, b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	dfs_sz(1, 1);
	dfs_hld(1, 1, 1);
	while (q--) {
		ll t;
		cin >> t;
		if (t == 1) {
			ll s, x;
			cin >> s >> x;
            x = abs(x);
			v[s] = x;
			update(id[s], v[s]);
		} else {
			ll a, b;
			cin >> a >> b;
			ll res = path(a, b)*2 - v[a] - v[b];
			cout << res << '\n';
		}
	}
}