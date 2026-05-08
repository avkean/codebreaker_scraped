#pragma GCC optimize("O3,inline")
#include <bits/stdc++.h>
 
using namespace std;
 
using ll = long long;
#define int ll

using ii = pair<int, int>;
using iii = pair<int, ii>;
 
constexpr int MAXN = 100000 + 5;
constexpr int INF = 1e18 + 5;
constexpr int LOG = 20;

struct PersistentSegTree {
	struct Node {
		int val; int l, r;
		Node(int v = 0, int _l = -1, int _r = -1): val(v), l(_l), r(_r) {}
	};
	int n;
	vector<Node> st;
	PersistentSegTree(int _n = 0): n(_n) {
		if (n > 0) st.reserve(20 * n);
	}
	
	void init(int _n) {
		n = _n; st.clear();
		if (n > 0) st.reserve(20 * n);
	}
	
	int build_zero() {
		return -1;
	}
	
	void pull(int id) {
		int v = 0;
		if (st[id].l != -1) v += st[st[id].l].val;
		if (st[id].r != -1) v += st[st[id].r].val;
		st[id].val = v;
	}
	
	int add(int root, int pos, int delta) {
		return add(root, 0, n-1, pos, delta);
	}
	
	int add(int id, int s, int e, int pos, int delta) {
		int cur;
		if (id == -1) {
			cur = (int) st.size();
			st.emplace_back(0, -1, -1);
		}
		else {
			cur = (int) st.size();
			st.push_back(st[id]);
		}
		
		if (s == e) {
			st[cur].val += delta; return cur;
		}
		
		int m = (s + e) >> 1;
		if (pos <= m) {
			int ch = (id == -1 ? -1 : st[id].l);
			st[cur].l = add(ch, s, m, pos, delta);
		}
		else {
			int ch = (id == -1 ? -1 : st[id].r);
			st[cur].r = add(ch, m+1, e, pos, delta);
		}
		pull(cur);
		return cur;
	}

	int query(int root, int l, int r) const {
		return query(root, 0, n-1, l, r);
	}

	int query(int id, int s, int e, int l, int r) const {
		if (id == -1 || r < s || e < l) return 0;
		if (l <= s && e <= r) return st[id].val;
		int m = (s + e) >> 1; int res = 0;
		if (l <= m) res += query(st[id].l, s, m, l, r);
		if (r > m) res += query(st[id].r, m+1, e, l, r);
		return res;
	}
};

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

	int N, P; cin >> N >> P;
	vector<int> A(N);
	for (int i = 0; i < N; ++i) cin >> A[i];

	vector<ii> B(N);
	for (int i = 0; i < N; ++i) {
		B[i] = ii{A[i], i};
	}
	
	sort(B.begin(), B.end(), greater<ii>{});

	PersistentSegTree st(N);

	vector<int> roots;
	for (int i = 0; i < N; ++i) {
		roots.emplace_back(st.add(roots.empty() ? -1 : roots.back(), B[i].second, 1));
	}
	
	while (P--) {
		int l, r, x; cin >> l >> r >> x;
		l--, r--;
		
		int lo = 0; int hi = N-1; int ans = 0;
		while (lo <= hi) {
			int mid = (lo + hi) / 2;
			if (st.query(roots[mid], l, r) >= x) {
				ans = mid;
				hi = mid - 1;
			}
			else lo = mid + 1;
		}
		
		cout << B[ans].first << '\n';
	}
}
