#include <bits/stdc++.h>
using namespace std;

const int N = 5e3 + 10;
int n, m, stk[N], tp, hd[N], tpp[N], cnt;
short R[N][N], D[N][N], st[N][N];
long long ans;
string s[N];
vector<int> v[N];

struct node {
	short u, d, l, r;
} a[N * N];

struct Tnode {
	short fa[N];
	int val[N];

	inline int find(int x) {
		if (x == fa[x]) return x;
		return fa[x] = find(fa[x]);
	}

	inline void init() {
		for (int i = 1; i <= m; i++)
			fa[i] = i, val[i] = 1e9;
	}

	inline void upd(int l, int r, int x) {
		int u = find(l);
		while (u <= r)
			val[u] = x, fa[u] = u + 1, u = find(u);
	}
} t[N << 2];

inline bool cmp(node p, node q) {
	return (p.r - p.l + 1) * (p.d - p.u + 1) < (q.r - q.l + 1) * (q.d - q.u + 1);
}

inline void update(int u, int l, int r, int L, int R, int LL, int RR, int x) {
	if (l >= L && r <= R) t[u].upd(LL, RR, x);
	else {
		int mid = (l + r) >> 1;
		if (L <= mid) update(u << 1, l, mid, L, R, LL, RR, x);
		if (R > mid) update(u << 1 | 1, mid + 1, r, L, R, LL, RR, x);
	}
}

inline int query(int u, int l, int r, int M, int x) {
	if (l == r) return t[u].val[x];
	else {
		int mid = (l + r) >> 1;
		if (M <= mid) return min(t[u].val[x], query(u << 1, l, mid, M, x));
		else return min(t[u].val[x], query(u << 1 | 1, mid + 1, r, M, x));
	}
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	cin >> n >> m;
	for (int i = 2; i <= n + 1; i++) {
		cin >> s[i];
		s[i] = " 1" + s[i] + "1";
	}
	s[1] = s[n + 2] = " ";
	for (int i = 1; i <= m + 2; i++)
		s[1] += "1", s[n + 2] += "1";
	n += 2, m += 2;

	for (int i = m; i >= 1; i--)
		for (int j = 1; j <= n; j++) {
			if (s[j][i] == '0') R[j][i] = 0;
			else R[j][i] = R[j][i + 1] + 1;
		}
	for (int i = n; i >= 1; i--)
		for (int j = 1; j <= m; j++) {
			if (s[i][j] == '0') D[i][j] = 0;
			else D[i][j] = D[i + 1][j] + 1;
		}
	for (int i = 1; i <= m; i++)
		st[i][++tpp[i]] = n, hd[i] = 1;

	for (int i = n; i >= 2; i--) {
		tp = 0;
		for (int j = 1; j <= m; j++)
			v[j].clear();

		for (int j = 1; j <= m; j++) {
			while (tp > 0 && D[i][stk[tp]] <= D[i][j])
				v[stk[tp]].push_back(j), tp--;
			if (tp > 0) v[stk[tp]].push_back(j);
			stk[++tp] = j;
		}

		for (int j = 2; j <= m; j++) {
			tp = 0;
			while (hd[j] <= tpp[j] && st[j][hd[j]] > i + D[i][j - 1])
				hd[j]++;
			while (tpp[j] >= hd[j] && R[st[j][tpp[j]]][j] <= R[i - 1][j])
				stk[++tp] = st[j][tpp[j]], tpp[j]--;
			if (tpp[j] >= hd[j]) stk[++tp] = st[j][tpp[j]];
			st[j][++tpp[j]] = i - 1;

			int t = 1, lst = 0;
			for (auto &k : v[j - 1]) {
				if (k > j + R[i - 1][j]) break;
				while (t <= tp && R[stk[t]][j] < k - j)
					t++;
				if (t <= tp && stk[t] > lst && stk[t] <= i + D[i][k] && i < stk[t] && j < k) a[++cnt] = {short(i), short(stk[t] - 1), short(j), short(k - 1)};
				lst = i + D[i][k];
			}
		}
	}

	for (int i = 1; i <= 4 * n; i++)
		t[i].init();

	sort(a + 1, a + cnt + 1, cmp);
	for (int i = 1; i <= cnt; i++)
		update(1, 1, n, a[i].u, a[i].d, a[i].l, a[i].r, (a[i].r - a[i].l + 1) * (a[i].d - a[i].u + 1));

	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			if (s[i][j] == '0') ans += query(1, 1, n, i, j);
	cout << ans;
	return 0;
}
