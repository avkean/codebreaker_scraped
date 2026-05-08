#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
#define int long long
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

int N, M, A[500005], X[500005], B[500005], Y[500005], pos[1000005], PX[500005], PY[500005];
bool need_swap, has[1000005];
stack<ii> lb, rb;
iiiii ans;

struct node {
	node *left, *right;
	int S, E, pv;
	ii val;
	node(int _s, int _e) : S(_s), E(_e), pv(0) {
		if (S == E) {
			val = mp(-(int)1e16, S);
			return;
		}
		int M = (S + E) >> 1;
		left = new node(S, M);
		right = new node(M + 1, E);
		val = max(left->val, right->val);
	}
	void prop() {
		if (S == E || !pv) return;
		left->val.first += pv;
		left->pv += pv;
		right->val.first += pv;
		right->pv += pv;
		pv = 0;
	}
	void upd(int l, int r, int v) {
		if (l > E || r < S) return;
		if (l <= S && E <= r) {
			val.first += v;
			pv += v;
			return;
		}
		prop();
		left->upd(l, r, v);
		right->upd(l, r, v);
		val = max(left->val, right->val);
	}
} *root;

void reset() {
	while (!lb.empty()) lb.pop();
	while (!rb.empty()) rb.pop();
	memset(PX, 0, sizeof PX);
	memset(PY, 0, sizeof PY);
	memset(pos, 0, sizeof pos);
	memset(has, 0, sizeof has);
}

void run() {
	for (int i = 1; i <= N; i++) {
		pos[A[i]] = i;
		PX[i] = PX[i - 1] + X[i];
	}
	for (int i = 1; i <= M; i++)
		PY[i] = PY[i - 1] + Y[i];
	int S = accumulate(X + 1, X + 1 + N, 0ll), P = -1;
	iii local_ans = mt(g0(ans), -1ll, -1ll);
	for (int i = 1, r_S = 0; i <= N; i++) {
		r_S += X[i];
		if (r_S >= (S + 1) / 2) {
			P = i;
			break;
		}
	}
	// cout << "P " << P << '\n';
	assert(P != -1);
	root = new node(1, M);
	for (int i = 1; i <= M; i++) {
		
		if (pos[B[i]] == P) {
			root->upd(1, i, (int)-1e17);
			continue;
		}
		
		int cur_l = 1, cur_r = N;
		root->upd(i, i, (int)1e16 - PY[i - 1]);
		if (pos[B[i]]) {
			if (pos[B[i]] <= P) cur_l = pos[B[i]] + 1;
			if (pos[B[i]] >= P) cur_r = pos[B[i]] - 1;
		}
		
		while (!lb.empty() && lb.top().first < cur_l) {
			int curr = lb.top().second, curr_2 = lb.top().first;
			lb.pop();
			int nxt = (lb.empty() ? 0 : lb.top().second) + 1;
			root->upd(nxt, curr, -(PX[cur_l - 1] - PX[curr_2 - 1]));
		}
		lb.emplace(cur_l, i);
		
		while (!rb.empty() && rb.top().first > cur_r) {
			int curr = rb.top().second, curr_2 = rb.top().first;
			rb.pop();
			int nxt = (rb.empty() ? 0 : rb.top().second + 1);
			root->upd(nxt, curr, -(PX[curr_2] - PX[cur_r]));
		}
		rb.emplace(cur_r, i);
		
		root->upd(i, i, PX[cur_r] - PX[cur_l - 1]);
		// cout << "@ " << i << ' ' << cur_l << ' ' << cur_r << ' ' << root->val.first + PY[i] << '\n';
		local_ans = max(local_ans, mt(root->val.first + PY[i], root->val.second, i));
	}
	if (g0(local_ans) > g0(ans)) {
		int l1, r1, l2 = g1(local_ans), r2 = g2(local_ans);
		assert(l2 <= r2);
		for (int i = l2; i <= r2; i++) has[B[i]] = 1;
		if (has[A[P]]) {
			l1 = r1 = 0;
		} else {
			l1 = r1 = P;	
			while (l1 > 1) {
				if (!has[A[l1 - 1]]) l1--;
				else break;
			}
			while (r1 < N) {
				if (!has[A[r1 + 1]]) r1++;
				else break;
			}
		}
		if (need_swap) {
			swap(l1, l2);
			swap(r1, r2);
		}
		ans = mt(g0(local_ans), l1, r1, l2, r2);
	}
}

main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> N >> M;
	for (int i = 1; i <= N; i++) cin >> A[i];
	for (int i = 1; i <= N; i++) cin >> X[i];
	for (int i = 1; i <= M; i++) cin >> B[i];
	for (int i = 1; i <= M; i++) cin >> Y[i];
	ans = max(mt(accumulate(X + 1, X + 1 + N, 0ll), 1ll, N, 0ll, 0ll), mt(accumulate(Y + 1, Y + 1 + M, 0ll), 0ll, 0ll, 1ll, M));
	// cout << "OR " << g0(ans) << '\n';
	run();
	swap(N, M);
	swap(A, B);
	swap(X, Y);
	reset();
	need_swap = 1;
	run();
	cout << g0(ans) << '\n' << g1(ans) << ' ' << g2(ans) << '\n' << g3(ans) << ' ' << g4(ans) << '\n';
}
