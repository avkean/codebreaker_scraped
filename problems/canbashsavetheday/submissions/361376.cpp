// LUOGU_RID: 112566928
#include <bits/stdc++.h>

using namespace std;

const int N = 4e5 + 5, M = 1.3e7 + 5;
#define int long long
#define ll long long
#define pb push_back

int n, q, cnt, idx;
int a[N], book[N];
vector<array<int, 2>> e[N];
int g[N], v[N<<1], w[N<<1], nxt[N<<1], tot = 1;
int sz[N], mxs[N], vis[N], rt[N];
int col[N][40];
ll dis[N][40];
int ch[M][2], id[M], c[M][2];
ll s[M][2];

inline void add(int x, int y, int z) {
	v[++tot] = y, w[tot] = z, nxt[tot] = g[x], g[x] = tot;
	v[++tot] = x, w[tot] = z, nxt[tot] = g[y], g[y] = tot;
}

void pre_dfs(int x, int fa) {
	vector<array<int, 2>> son;
	for (auto o : e[x]) if (o[0] != fa) son.pb(o), pre_dfs(o[0], x);
	swap(e[x], son);
}

void dfs(int x) {
	auto son = e[x];
	if (son.size() <= 2u) {
		for (auto o : son) add(x, o[0], o[1]), dfs(o[0]);
		return;
	}
	if (son.size() == 3u) {
		add(x, ++cnt, 0), add(x, son[2][0], son[2][1]);
		e[cnt].pb(son[0]), e[cnt].pb(son[1]);
		dfs(cnt), dfs(son[2][0]);
		return;
	}
	int ls = ++cnt, rs = ++cnt;
	add(x, ls, 0), add(x, rs, 0);
	for (auto o : son) e[ls].pb(o), swap(ls, rs);
	dfs(ls), dfs(rs);
}

int getrt(int x, int fe, int sum) {
	sz[x] = 1;
	int rt = 0;
	for (int i = g[x]; i; i = nxt[i]) if ((i >> 1) != fe && !vis[i>>1]) {
		int y = v[i];
		int k = getrt(y, i >> 1, sum);
		sz[x] += sz[y];
		if (!rt || mxs[k] < mxs[rt]) rt = k;
	}
	if (fe) {
		mxs[fe] = max(sz[x], sum - sz[x]);
		if (!rt || mxs[fe] < mxs[rt]) rt = fe; 
	}
	return rt;
}

int build(int e, int dep, int sum) {
	e = getrt(e, 0, sum);
	if (!e) return 0;
	vis[e] = 1;
	int p = ++idx; id[p] = e;
	function<void(int, int, ll, int)> dfs = [&](int x, int fa, ll now, int o) {
		col[x][dep] = o, dis[x][dep] = now, sz[x] = 1;
		for (int i = g[x]; i; i = nxt[i]) if (!vis[i>>1]) {
			int y = v[i], z = w[i];
			if (y == fa) continue;
			dfs(y, x, now + z, o), sz[x] += sz[y];
		}
	};
	int x = v[e<<1], y = v[e<<1|1];
	dfs(x, y, 0, 0), dfs(y, x, 0, 1);
	ch[p][0] = build(x, dep + 1, sz[x]);
	ch[p][1] = build(y, dep + 1, sz[y]);
	return p;
}

inline int cpy(int p) {
	int q = ++idx;
	id[q] = id[p];
	for (auto o : {0, 1}) ch[q][o] = ch[p][o], s[q][o] = s[p][o], c[q][o] = c[p][o];
	return q;
}

int ins(int p, int dep, int x, int v) {
	if (!p) return 0;
	p = cpy(p);
	int o = col[x][dep];
	s[p][o] += v * dis[x][dep], c[p][o] += v;
	ch[p][o] = ins(ch[p][o], dep + 1, x, v);
	return p;
}

ll qry(int p, int dep, int x) {
	if (!p) return 0;
	int o = col[x][dep];
	return s[p][o^1] + 1ll * c[p][o^1] * (dis[x][dep] + w[id[p]<<1]) + qry(ch[p][o], dep + 1, x);
}

signed main()
{
	scanf("%d%d", &n, &q), cnt = n;
	for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
	for (int i = 1, x, y, z; i < n; i++) {
		scanf("%d%d%d", &x, &y, &z), e[x].pb({y, z}), e[y].pb({x, z});
	}
	pre_dfs(1, 0), dfs(1);
	rt[0] = build(1, 0, n);
	for (int i = 1; i <= n; i++) {
		rt[i] = ins(rt[i-1], 0, a[i], 1);
	}
	ll ans = 0;
	for (int i = 1; i <= q; i++) {
		int o; scanf("%d", &o);
		if (o == 1) {
			int l, r, v; scanf("%d%d%d", &l, &r, &v);
			printf("%lld\n", ans = (qry(rt[r], 0, v) - qry(rt[l-1], 0, v)));
		}
		else {
			int x; scanf("%d", &x);
			rt[x] = ins(rt[x], 0, a[x], -1);
			swap(a[x], a[x+1]);
			rt[x] = ins(rt[x], 0, a[x], 1);
		}
	}
	return 0;
}