#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n;
vector<vector<ll>> adj; vector<ll> pre, sz;
ll cnt = 0;

void dfs(ll u, ll p){
	pre[u] = cnt++;
	sz[u] = 1;
	for (auto v : adj[u]){
		if (v == p) continue;
		dfs(v,u);
		sz[u] += sz[v];
	}
}

struct Tree {
    ll n;
    vector<vector<ll>> st;

    Tree(ll n_ = 0) { init(n_); }

    void init(ll n_) {
        n = n_;
        st.assign(4 * n + 4, {});
    }

    void build(ll p, ll l, ll r, const vector<ll> &a) {
        if (l == r) {
            st[p] = {a[l]};
            return;
        }
        ll m = (l + r) / 2;
        build(p * 2, l, m, a);
        build(p * 2 + 1, m + 1, r, a);
        st[p].resize(st[p * 2].size() + st[p * 2 + 1].size());
        merge(st[p * 2].begin(), st[p * 2].end(), st[p * 2 + 1].begin(), st[p * 2 + 1].end(), st[p].begin());
    }

    void build(const vector<ll> &a) {
        init(a.size());
        build(1, 0, n - 1, a);
    }

    ll cnt(ll L, ll R, ll x) { return cnt(1, 0, n - 1, L, R, x); }

    ll cnt(ll p, ll l, ll r, ll L, ll R, ll x) {
        if (R < l || r < L) return 0;
        if (L <= l && r <= R) {
            auto it = upper_bound(st[p].begin(), st[p].end(), x);
            return st[p].end() - it;
        }
        ll m = (l + r) / 2;
        return cnt(p * 2, l, m, L, R, x) + cnt(p * 2 + 1, m + 1, r, L, R, x);
    }
};

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
    
    cin >> n;
    vector<ll> a(n); for (auto& x : a) cin >> x;
    pre.resize(n); sz.resize(n);
    adj.resize(n);
    for (ll i = 1; i < n; i++) {
		ll x; cin >> x; x--;
		adj[i].push_back(x);
		adj[x].push_back(i);
	}
	dfs(0, -1);
	vector<ll> e(n);
	for (ll i = 0; i < n; i++) e[pre[i]] = a[i];
	Tree st; st.build(e);
	for (ll i = 0; i < n; i++) {
		cout << st.cnt(pre[i], pre[i] + sz[i] - 1, a[i]) << '\n';
	}
}
