#include <bits/stdc++.h>
using namespace std;

struct node {
	int s, e, m;
	long long v, lazy;
	node* l, * r;

	node(int _s, int _e) : s(_s), e(_e), m((_s + _e) >> 1), v(1e15), lazy(0) {
		if (s != e)
			l = new node(s, m),
			r = new node(m + 1, e);
	}

	void prop() {
		if (s == e || lazy == 0) return;
		l->lazy += lazy;
		r->lazy += lazy;
		l->v += lazy;
		r->v += lazy;
		lazy = 0;
	}

	void pupd(int a, long long x) {
		if (s == e) {
			v += x;
			return;
		}
		prop();
		if (a <= m) l->pupd(a, x);
		else r->pupd(a, x);
		v = min(l->v, r->v);
	}

	void upd(int a, int b, long long x) {
		if (b < s || a > e) return;
		if (a <= s && b >= e) {
			v += x;
			lazy += x;
			return;
		}
		prop();
		l->upd(a, b, x);
		r->upd(a, b, x);
		v = min(l->v, r->v);
	}

	long long pqry(int a) {
		if (s == e) return v;
		prop();
		if (a <= m) return l->pqry(a);
		return r->pqry(a);
	}

	long long qry(int a, int b) {
		if (b < s || a > e) return 1e15;
		if (a <= s && b >= e) return v;
		prop();
		return min(l->qry(a, b), r->qry(a, b));
	}
};

vector<long long> tree;

void upd(int n, long long x) {
	while (n < tree.size()) {
		tree[n] += x;
		n += n & (-n);
	}
}

long long qry(int a) {
	long long ans = 0;
	while (a > 0) {
		ans += tree[a];
		a -= a & (-a);
	}
	return ans;
}

vector<vector<pair<int, int>>> adjlist;

int ccd;
vector<int> ss, cd, cp, cs, nd;
vector<long long> npew, pls = { 0 };
vector<vector<int>> pre, post, kpa, csnd;
vector<node*> roots;

void dfs1(int n, int p, long long pl) {
	pre[ccd][n] = cs[ccd]++;
	if (ccd) roots[ccd]->pupd(pre[ccd][n], pl);
	else pls[pre[0][n] + 1] = pl;
	ss[n] = 1;
	for (auto i : adjlist[n]) {
		if (i.first == p || cd[i.first] != -1) continue;
		if (ccd == 0) kpa[0][i.first] = n, nd[i.first] = nd[n] + 1, npew[i.first] = i.second;
		csnd[ccd][i.first] = csnd[ccd][n] + 1;
		dfs1(i.first, n, pl + i.second);
		ss[n] += ss[i.first];
	}
	post[ccd][n] = cs[ccd] - 1;
}

int dfs2(int n, int p, int css) {
	int cmss = -1, cmssi = -1;
	for (auto i : adjlist[n]) {
		if (i.first == p || cd[i.first] != -1) continue;
		if (ss[i.first] > cmss) {
			cmss = ss[i.first];
			cmssi = i.first;
		}
	}
	if (cmss > css) return dfs2(cmssi, n, css);
	return n;
}

void dfs3(int n) {
	if (n == -1) {
		ccd = 0;
		csnd[0][0] = 0;
		dfs1(0, -1, 0);
		int cc = dfs2(0, -1, ss[0] >> 1);
		cd[cc] = 0;
		dfs3(cc);
		return;
	}
	ccd = cd[n] + 1;
	csnd[ccd][n] = 0;
	pre[ccd][n] = cs[ccd]++;
	for (auto i : adjlist[n]) {
		if (cd[i.first] != -1) continue;
		csnd[ccd][i.first] = 1;
		dfs1(i.first, -1, i.second);
		int cc = dfs2(i.first, -1, ss[i.first] >> 1);
		cp[cc] = n;
		cd[cc] = ccd;
		dfs3(cc);
		ccd = cd[n] + 1;
	}
	post[ccd][n] = cs[ccd] - 1;
}

int lca(int a, int b) {
	if (nd[a] < nd[b]) swap(a, b);
	for (int i = 0; i < 18; i++) if ((nd[a] - nd[b]) & (1LL << i)) a = kpa[i][a];
	if (a == b) return a;
	for (int i = 17; i >= 0; i--) {
		if (kpa[i][a] == kpa[i][b]) continue;
		a = kpa[i][a];
		b = kpa[i][b];
	}
	return kpa[0][a];
}

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int N, Q, a, b, c; cin >> N >> Q;
	long long d;
	adjlist.resize(N, {});
	tree.resize(N + 2, 0);
	pls.resize(N + 2, 0);
	ss.resize(N, 1);
	cd.resize(N, -1);
	cp.resize(N, -1);
	cs.resize(19, 0);
	nd.resize(N, 0);
	npew.resize(N, 0);
	pre.resize(19, vector<int>(N, 0));
	post.resize(19, vector<int>(N, 0));
	kpa.resize(19, vector<int>(N, -1));
	csnd.resize(19, vector<int>(N, 0));
	for (int i = 0; i < 19; i++) roots.push_back(new node(0, N - 1));
	roots[0]->upd(0, N - 1, -1e15);
	vector<int> grape(N, 0);
	for (int i = 0; i < N - 1; i++) {
		cin >> a >> b >> c; a--, b--;
		adjlist[a].push_back({ b, c });
		adjlist[b].push_back({ a, c });
	}
	dfs3(-1);
	for (int i = 1; i <= N + 1; i++) tree[i] = pls[i] - pls[i - (i & (-i))];
	for (int i = 1; i < 18; i++) {
		for (int j = 0; j < N; j++) {
			if (kpa[i - 1][j] == -1) continue;
			kpa[i][j] = kpa[i - 1][kpa[i - 1][j]];
		}
	}
	//for (int i = 0; i < N; i++) cout << roots[0]->qry(pre[0][i], pre[0][i]) << ' ';
	//cout << '\n';
	for (int i = 0; i < Q; i++) {
		cin >> a >> b; b--;
		if (a == 1) {
			long long ans = 1e15, ccp = b, bd = qry(pre[0][b] + 1);
			for (int j = cd[b] + 1; j > 0; j--) {
				int clca = lca(b, ccp);
				ans = min(ans, roots[j]->qry(pre[j][ccp], post[j][ccp]) + bd + qry(pre[0][ccp] + 1) - 2 * qry(pre[0][clca] + 1));
				ccp = cp[ccp];
			}
			cout << (ans == 1e15 ? -1 : ans) << '\n';
		}
		else if (a == 2) {
			for (int j = cd[b] + 1; j > 0; j--) roots[j]->pupd(pre[j][b], (grape[b] ? 1e15 : -1e15));
			grape[b] = 1 - grape[b];
		}
		else {
			cin >> c >> d; c--;
			if (csnd[0][b] < csnd[0][c]) swap(b, c);
			d -= npew[b]; npew[b] += d;
			upd(pre[0][b] + 1, d);
			upd(post[0][b] + 2, -d);
			if (cd[b] < cd[c]) swap(b, c);
			for (int j = cd[c] + 1; j > 0; j--) {
				if (csnd[j][b] < csnd[j][c]) swap(b, c);
				roots[j]->upd(pre[j][b], post[j][b], d);
			}
		}
	}
}