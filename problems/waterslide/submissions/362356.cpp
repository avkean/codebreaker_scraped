#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
//~ #define int long long
#define mp make_pair
#define mt make_tuple
#define pb push_back
#define ppb pop_back
#define eb emplace_back
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
#define g4(a) get<4>(a)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
using db = double;
using ll = long long;
using ld = long double;
using ii = pair<int, int>;
using iii = tuple<int, int, int>;
using iiii = tuple<int, int, int, int>;
using iiiii = tuple<int, int, int, int, int>;
template<class key, class value = null_type, class cmp = less<key> >
using ordered_set = tree<key, value, cmp, rb_tree_tag, tree_order_statistics_node_update>;

int n, q, a[500005], v[500005], r1[500005], c1[500005], r2[500005], c2[500005], instruct1[500005], instruct2[500005], ft1[500005], ft2[500005];
ii check[500005], ans[500005];
vector<iii> instruct_qu[500005];
vector<iii> check_qu[500005], ans_qu[500005];

int ls(int x) { return x & -x; }

int qry(int p, int ft[]) {
	int r = 0;
	for (; p; p -= ls(p)) r += ft[p];
	return r;
}

int kth(int k, int ft[]) {
	int pos = 0, sf = 0;
	for (int i = 20; i >= 0; i--) {
		if (pos + (1 << i) <= n && ft[pos + (1 << i)] + sf <= k) {
			sf += ft[pos + (1 << i)];
			pos += (1 << i);
		}
	}
	return pos;
}

void upd(int p, int ft[]) {
	for (; p <= n; p += ls(p)) ft[p]++;
}

struct node3 {
	node3 *left, *right;
	int S, E, val;
	node3(int _s, int _e) : S(_s), E(_e) {
		if (S == E) {
			val = a[S + 1];
			return;
		}
		int M = (S + E) >> 1;
		left = new node3(S, M);
		right = new node3(M + 1, E);
		val = min(left->val, right->val);
	}
	int qry(int l, int r) {
		if (l > E || r < S) return (int)1e9;
		if (l <= S && E <= r) return val;
		return min(left->qry(l, r), right->qry(l, r));
	}
} *root3;

void settle1() {
	memset(ft1, 0, sizeof ft1);
	for (int i = 1; i <= n; i++) {
		upd(v[i], ft1);
		for (auto [k, ty, idx] : instruct_qu[i]) {
			(ty == 1 ? instruct1 : instruct2)[idx] = kth(k, ft1);
		}
	}
}

void settle2() {
	memset(ft2, 0, sizeof ft2);
	for (int i = 0; i <= n; i++) {
		if (i > 0) upd(a[i], ft2);
		for (auto [l, r, idx] : check_qu[i]) {
			int lft_moves = qry(r, ft2) - qry(l - 1, ft2);
			check[idx] = mp(r - (r - l + 1), c2[idx] - ((r - l + 1) - lft_moves));
		}
	}
}

void settle3() {
	memset(ft2, 0, sizeof ft2);
	for (int i = 0; i <= n; i++) {
		if (i > 0) upd(a[i], ft2);
		for (auto [l, r, idx] : ans_qu[i]) {
			int lft_moves = qry(r, ft2) - qry(l - 1, ft2);
			ans[idx] = mp(r - (r - l + 1), c1[idx] - ((r - l + 1) - lft_moves));
		}
	}
}

main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		v[a[i]] = i;
	}
	root3 = new node3(0, n - 1);
	cin >> q;
	for (int i = 1; i <= q; i++) {
		cin >> r1[i] >> c1[i] >> r2[i] >> c2[i];
		if (r1[i] > r2[i]) {
			swap(r1[i], r2[i]);
			swap(c1[i], c2[i]);
		}
		if (r1[i] != c1[i]) instruct_qu[r1[i]].eb(r1[i] - c1[i], 1, i);
		if (r2[i] != c2[i]) instruct_qu[r2[i]].eb(r2[i] - c2[i], 2, i);
	}
	settle1();
	for (int i = 1; i <= q; i++) {
		if (r1[i] != r2[i]) {
			check_qu[instruct2[i]].eb(r2[i] - (r2[i] - r1[i]) + 1, r2[i], i);
		}
	}
	settle2();
	for (int i = 1; i <= q; i++) {
		if (r1[i] == r2[i]) check[i] = mp(r2[i], c2[i]);
		if (check[i] != mp(r1[i], c1[i])) {
			int diff = root3->qry(min(instruct1[i], instruct2[i]), max(instruct1[i], instruct2[i]) - 1);
			int lvl = diff - 1;
			ans_qu[instruct1[i]].eb(r1[i] - (r1[i] - lvl) + 1, r1[i], i);
		}
	}
	settle3();
	for (int i = 1; i <= q; i++) {
		ii out;
		if (check[i] == mp(r1[i], c1[i])) {
			out = check[i];
		} else {
			out = ans[i];
		}
		cout << out.first << ' ' << out.second << '\n';
	}
}
