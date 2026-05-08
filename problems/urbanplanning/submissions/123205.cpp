#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5, K = 17;
int n, p, siz[N], dep[N], par[N][K], fa[N], son[N][K], sec[N], id[N], eid[N], dfn, all, root;
bool vis[N];
vector<int> e[N];
long long dis_all[N], dis_sub[N], sum[N], ans[N];
tuple<long long, int, int> val[N][2];
long long buc[N];
void dfs(int u) {
	id[u] = ++dfn;
	siz[u] = 1;
	dis_sub[u] = son[u][0] = sec[u] = 0;
	for (auto v : e[u]) {
		if (v == fa[u]) continue;
		fa[v] = par[v][0] = u;
		for (int k = 1; k < K; ++k)
			par[u][k] = par[par[u][k - 1]][k - 1];
		dep[v] = dep[u] + 1;
		dfs(v), siz[u] += siz[v];
		dis_sub[u] += dis_sub[v] + siz[v];
		if (siz[son[u][0]] < siz[v]) sec[u] = son[u][0], son[u][0] = v;
		else if (siz[sec[u]] < siz[v]) sec[u] = v;
	}
	for (int k = 1; k < K; ++k)
		son[u][k] = son[son[u][k - 1]][k - 1];
	eid[u] = dfn;
} 
void dfs1(int u, long long cur) {
	dis_all[u] = cur;
	for (auto v : e[u]) {
		if (v == fa[u]) continue;
		sum[v] = sum[u] + siz[v];
		dfs1(v, cur + n - 2 * siz[v]);
	}
}
void find_root(int u, int fa) {
	siz[u] = 1;
	int mx_siz = 0;
	for (auto v : e[u]) {
		if (v == fa || vis[v]) continue;
		find_root(v, u);
		mx_siz = max(mx_siz, siz[v]);
		siz[u] += siz[v];
	}
	mx_siz = max(mx_siz, all - siz[u]);
	if (mx_siz <= all / 2) root = u;
}
struct node {
	int bel, dep;
	long long val;
} pot[N * 3];
struct query {
	int bel, dep, u;
} qry[N]; 
int lim, p1, p2, hsc;
inline tuple<long long, int, int> get(int x, int y) {
	if (fa[x] == y) return val[x][0];
	return val[y][1];
}
void dfs2(int u, int fa, int bel, int dep, long long yzc) {
	ans[u] = min(ans[u], yzc - 1ll * dep * hsc);
	lim = max(lim, dep);
	auto cur = get(u, fa);
	siz[u] = 1;
	long long val = get<0>(cur);
	int dis = get<1>(cur), coef = get<2>(cur);
	for (int o = 0; o < 3; ++o)
		if (++dis >= dep) pot[++p1] = {bel, dis - dep, val - 1ll * dis * coef};
	qry[++p2] = {bel, dep, u};
	for (auto v : e[u]) {
		if (vis[v] || v == fa) continue;
		dfs2(v, u, bel, dep + 1, yzc);
		siz[u] += siz[v];
	}
}
void work() {
	memset(buc, 0x3f, (lim + 1) * 8);
	for (int l = 1, r, ptr = 1; l <= p1; l = r) {
		int bel = pot[l].bel;
		for (; ptr <= p2 && qry[ptr].bel == bel; ++ptr) 
			ans[qry[ptr].u] = min(ans[qry[ptr].u], buc[qry[ptr].dep]);
		for (r = l; r <= p1 && pot[r].bel == bel; ++r)
			buc[pot[r].dep] = min(buc[pot[r].dep], pot[r].val);
	}	
}
void solve(int u) {
	vis[u] = true;
	lim = p1 = p2 = 0;
	for (auto v : e[u]) {
		if (vis[v]) continue;
		auto cur = get(u, v);
		hsc = get<2>(cur), dfs2(v, u, v, 1, get<0>(cur));
	}
	work();
	ans[u] = min(ans[u], buc[0]);
	reverse(pot + 1, pot + p1 + 1);
	reverse(qry + 1, qry + p2 + 1);
	work();
	for (auto v : e[u])
		if (!vis[v]) all = siz[v], find_root(v, 0), solve(root);
}
void solve() {
	scanf("%d%d", &n, &p);
	if (n == 1) {
		puts("0");
		return;
	}
	for (int i = 1; i <= n; ++i)
		e[i].clear();
	for (int i = 1; i < n; ++i) {
		int u, v;
		scanf("%d%d", &u, &v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfn = 0, dfs(1);
	dfs1(1, dis_sub[1]);
	for (int v = 2; v <= n; ++v) {
		int u = fa[v];
		{
			int x = v, s = 0;
			for (int k = K - 1; ~k; --k)
				if (son[x][k] && siz[son[x][k]] >= (siz[v] + 1) / 2) x = son[x][k], s += 1 << k;
			long long cur = 1ll * siz[v] * (dep[x] - dep[v]) - 2 * (sum[x] - sum[v]);
			val[v][0] = make_tuple(cur, s, siz[v]);
		} // find the center inside sub(v)
		{
			int x = u, all = n - siz[v], s = 0;
			for (int k = K - 1; ~k; --k)
				if (par[x][k] && n - siz[par[x][k]] >= (all + 1) / 2) x = par[x][k], s += 1 << k;
			if (n - siz[x] >= (all + 1) / 2) x = fa[x], ++s;
			long long cur = 1ll * all * (dep[u] - dep[x]) - 2 * (1ll * n * (dep[u] - dep[x]) - (sum[u] - sum[x]));
			for (int t = 0; t < 2; ++t) {
				int y = (t ? sec[x] : son[x][0]);
				if (!y || (id[v] >= id[y] && id[v] <= eid[y])) continue;
				if (siz[y] < (all + 1) / 2) continue;
				int z = x; x = y;
				for (int k = K - 1; ~k; --k)
					if (son[x][k] && siz[son[x][k]] >= (all + 1) / 2) x = son[x][k], s += 1 << k;
				cur += 1ll * all * (dep[x] - dep[z]) - 2 * (sum[x] - sum[z]);
				break;
			}
			val[v][1] = make_tuple(cur, s, n - siz[v]);
		} // find the center outside sub(v)
	}
	memset(vis + 1, false, n);
	all = n, find_root(1, 0);
	memset(ans + 1, 0x3f, n * 8);
	solve(root);
	for (int i = 1; i <= n; ++i)
		ans[i] += dis_all[i];
	if (p == 1) {
		printf("%lld\n", *min_element(ans + 1, ans + n + 1));
	} else if (p == 2) {
		printf("%lld\n", ans[1]);
	} else {
		for (int i = 1; i <= n; ++i)
			printf("%lld%c", ans[i], " \n"[i == n]);
	}
}
int main() {
	int t;
	scanf("%d", &t);
	while (t--)
		solve(); 
	return 0;
}