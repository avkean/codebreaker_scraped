#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second

#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define lbound(v, x) lower_bound(all(v), x) - v.begin()
#define ubound(v, x) upper_bound(all(v), x) - v.begin()
#define chmax(a, b) a = max(a, b)
#define chmin(a, b) a = min(a, b)

#define FOR1(a) for (int _ = 0; _ < (a); ++_)
#define FOR2(i, a) for (int i = 0; i < (a); ++i)
#define FOR3(i, a, b) for (int i = (a); i < (b); ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= (a); --i)
#define overload3(a, b, c, d, ...) d
#define REP(...) overload3(__VA_ARGS__, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define RREP(...) overload3(__VA_ARGS__, RFOR3, RFOR2, RFOR1)(__VA_ARGS__)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;

const ll INF = 4e16;

struct Edge {
	int x, y;
	ll a, b, c;
};

struct Node {
	int l, r, sum;
	Node() : l(0), r(0), sum(0) {}
};

struct PersistentSegTree {
	int n;
	vector<Node> tr;
	vi roots;

	PersistentSegTree() {}

	PersistentSegTree(int n_, int versions) : n(max(1, n_)) {
		tr.reserve(max(1, versions * 20));
		tr.pushb(Node());
		roots.pushb(0);
	}

	int update(int pre, int pos, int l, int r) {
		int cur = (int)tr.size();
		tr.pushb(tr[pre]);
		tr[cur].sum++;
		if (l == r) return cur;
		int mid = (l + r) >> 1;
		if (pos <= mid) {
			tr[cur].l = update(tr[pre].l, pos, l, mid);
		}
		else {
			tr[cur].r = update(tr[pre].r, pos, mid + 1, r);
		}
		return cur;
	}

	int query(int node, int a, int b, int l, int r) const {
		if (!node || l > b || r < a) return 0;
		if (a <= l && r <= b) return tr[node].sum;
		int mid = (l + r) >> 1;
		return query(tr[node].l, a, b, l, mid) + query(tr[node].r, a, b, mid + 1, r);
	}

	void add_version(int pos) {
		roots.pushb(update(roots.back(), pos, 1, n));
	}

	int range_query(int root, int l, int r) const {
		if (l > r) return 0;
		l = max(l, 1);
		r = min(r, n);
		if (l > r) return 0;
		return query(root, l, r, 1, n);
	}
};

struct Seg {
	int j;
	int l, r;
};

long long solve(int N, int M, int W, vi T, vi X, vi Y, vi A, vi B, vi C, vi L,
                vi R) {
	int n = N, m = M, w = W, total = m + 2;

	vector<Edge> edge(total);
	vi orderA, orderB(total);

	edge[0] = {0, 0, 0, 0, 0};
	REP(i, m) {
		edge[i + 1] = {X[i], Y[i], A[i], B[i], C[i]};
	}
	edge[m+1] = {n - 1, n - 1, INF / 2, INF / 2, 0};

	REP(i, total) orderB[i] = i;
	REP(i, 1, total) orderA.pushb(i);

	vvi out(n);
	REP(i, 1, total) {
		out[edge[i].x].pushb(i);
	}

	sort(all(orderA), [&](int i, int j) {
		if (edge[i].a != edge[j].a) return edge[i].a < edge[j].a;
		return i < j;
	});
	sort(all(orderB), [&](int i, int j) {
		if (edge[i].b != edge[j].b) return edge[i].b < edge[j].b;
		return i < j;
	});

	vi outPos(total, -1);
	REP(u, n) {
		sort(all(out[u]), [&](int i, int j) {
			if (edge[i].a != edge[j].a) return edge[i].a < edge[j].a;
			return i < j;
		});
		REP(i, (int)out[u].size()) outPos[out[u][i]] = i;
	}

	vi rCoord = R;
	sort(all(rCoord));
	rCoord.erase(unique(all(rCoord)), rCoord.end());

	vpii meal(w);
	REP(i, w) {
		meal[i] = mp(L[i], R[i]);
	}
	sort(all(meal));

	PersistentSegTree pst((int)rCoord.size(), w + 1);
	vi mealLefts;
	mealLefts.reserve(w);
	for (pii p : meal) {
		mealLefts.pushb(p.fir);
		pst.add_version(lbound(rCoord, p.sec) + 1);
	}

	auto cost = [&](ll a, ll b) {
		if (a > b || w == 0) return 0ll;
		int firstL = lbound(mealLefts, a);
		int maxR = ubound(rCoord, b);
		if (maxR == 0) return 0ll;
		ll sum = pst.range_query(pst.roots[w], 1, maxR);
		ll before = pst.range_query(pst.roots[firstL], 1, maxR);
		return sum - before;
	};

	vll dp(total, INF);
	dp[0] = 0;
	vector<deque<Seg>> dq(n);

	auto value = [&](int j, int i) {
		if (dp[j] >= INF) return INF;
		int u = edge[i].x;
		return dp[j] + T[u] * cost(edge[j].b + 1, edge[i].a - 1);
	};

	auto better = [&](int j1, int j2, int i) {
		return value(j1, i) <= value(j2, i);
	};

	auto add_decision = [&](int j) {
		if (dp[j] >= INF) return;

		int u = edge[j].y;
		if (out[u].empty()) return;

		int sz = out[u].size();
		int l = lower_bound(all(out[u]), edge[j].b, [&](int id, ll t) {
			return edge[id].a < t;
		}) - out[u].begin();
		if (l == sz) return;

		while (!dq[u].empty()) {
			Seg back = dq[u].back();
			// either current fully cover back, back fully cover current, or binary search to find the change point
			if (better(j, back.j, out[u][back.l])) {
				l = back.l;
				dq[u].popb();
			}
			else if (!better(j, back.j, out[u][back.r])) {
				l = back.r + 1;
				break;
			}
			else {
				int lo = back.l, hi = back.r;
				while (lo < hi) {
					int mid = (lo + hi) >> 1;
					if (better(j, back.j, out[u][mid])) hi = mid;
					else lo = mid + 1;
				}
				dq[u].back().r = lo - 1;
				l = lo;
				break;
			}
		}

		if (l < sz) dq[u].pushb({j, l, sz - 1});
	};

	int p = 0;
	for (int i : orderA) {
		while (p < total && edge[orderB[p]].b <= edge[i].a) {
			add_decision(orderB[p]);
			p++;
		}
		int u = edge[i].x;
		int pos = outPos[i];
		while (!dq[u].empty() && dq[u].front().r < pos) dq[u].popf();
		if (dq[u].empty()) continue;
		if (dq[u].front().l < pos) dq[u].front().l = pos;

		int j = dq[u].front().j;
		dp[i] = min(dp[i], edge[i].c + value(j, i));
	}

	return dp[m+1] >= INF ? -1 : dp[m+1];
}
