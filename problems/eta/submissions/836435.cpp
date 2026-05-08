#include <bits/stdc++.h>
using namespace std;
int n; vector<vector<int>> adj; vector<int> e, pre, sz;
int cnt = 0;

void dfs1(int i) {
	for (int j : adj[i]) {
		e[j] = e[i] + 1;
		dfs1(j);
	}
}

void dfs2(int u){
	pre[u] = cnt++;
	sz[u] = 1;
	for (auto v : adj[u]){
		dfs2(v);
		sz[u] += sz[v];
	}
}

struct Tree {
    int n;
    vector<vector<int>> st;

    Tree(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_;
        st.assign(4 * n + 4, {});
    }

    void build(int p, int l, int r, const vector<int> &a) {
        if (l == r) {
            st[p] = {a[l]};
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m, a);
        build(p * 2 + 1, m + 1, r, a);
        st[p].resize(st[p * 2].size() + st[p * 2 + 1].size());
        merge(st[p * 2].begin(), st[p * 2].end(), st[p * 2 + 1].begin(), st[p * 2 + 1].end(), st[p].begin());
    }

    void build(const vector<int> &a) {
        init(a.size());
        build(1, 0, n - 1, a);
    }

    int cnt(int L, int R, int x) { return cnt(1, 0, n - 1, L, R, x); }

    int cnt(int p, int l, int r, int L, int R, int x) {
        if (R < l || r < L) return 0;
        if (L <= l && r <= R) {
            auto [it1, it2] = equal_range(st[p].begin(), st[p].end(), x);
            return abs(it1 - it2);
        }
        int m = (l + r) / 2;
        return cnt(p * 2, l, m, L, R, x) + cnt(p * 2 + 1, m + 1, r, L, R, x);
    }
};

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
    
    cin >> n;
    adj.resize(n); e.resize(n); pre.resize(n); sz.resize(n);
    for (int i = 1; i < n; i++) {
		int x; cin >> x; x--;
		adj[x].emplace_back(i);
	}
	e[0] = 0; dfs1(0);
	dfs2(0);
	vector<int> e1(n);
	for (int i = 0; i < n; i++) e1[pre[i]] = e[i];
	Tree st; st.build(e1);
	int q; cin >> q;
	while (q --> 0) {
		int x, y; cin >> x >> y; x--;
		cout << st.cnt(pre[x], pre[x] + sz[x] - 1, y) << '\n';
	}
}
