#include<bits/stdc++.h>
using namespace std;
// ok now hand written version
// segtree beats with range add and chmin and range sum
#define int long long
constexpr int INF = 1e9;

struct JiRuYiSegTree {
	int s,e,m;
	JiRuYiSegTree *l, *r;

	int max1 = 0, max2 = -INF; // since default value for a node is 0
	int max_cnt = 1;

	int sum = 0;

	// lazy tags
	int lazy_add_max = 0, lazy_add_other = 0;

	JiRuYiSegTree(int s, int e) {
		this->s = s; this->e = e;
		m = s + (e-s) / 2;
		if (s != e) {
			l = new JiRuYiSegTree(s, m);
			r = new JiRuYiSegTree(m+1, e);
			pull();
		}
	}

	void self_add(int to_max, int to_other) {
		// assumes that in the end, max1 still > max2
		sum += max_cnt * to_max;
		sum += (e - s + 1 - max_cnt) * to_other;

		max1 += to_max;
		if (max2 != -INF) max2 += to_other;

		lazy_add_max += to_max;
		lazy_add_other += to_other;
	}

	void push() {
		if (!l) return;
		int cur_max = max(l->max1, r->max1);

		for (auto child : {l, r}) {
			if (child->max1 == cur_max) {
				child->self_add(lazy_add_max, lazy_add_other);
			} else {
				child->self_add(lazy_add_other, lazy_add_other);
			}
		}

		lazy_add_max = lazy_add_other = 0;
	}
	
	void pull() {
		sum = l->sum + r->sum;
		if (l->max1 == r->max1) {
			max1 = l->max1;
			max_cnt = l->max_cnt + r->max_cnt;
			max2 = max(l->max2, r->max2);
		} else if (l->max1 > r->max1) {
			max1 = l->max1;
			max_cnt = l->max_cnt;
			max2 = max(l->max2, r->max1);
		} else {
			max1 = r->max1;
			max_cnt = r->max_cnt;
			max2 = max(l->max1, r->max2);
		}
	}

	void chmin(int x, int y, int v) {
		if (x > e || y < s) return;
		if (x <= s && e <= y) {
			if (v >= max1) return;
			if (max2 < v && v < max1) {
				self_add(v - max1, 0);
				return;
			}
			// otherwise, v < max2: have to go to children
		}
		push();
		l->chmin(x, y, v);
		r->chmin(x, y, v);
		pull();
	}

	void range_add(int x, int y, int v) {
		if (x > e || y < s) return;
		if (x <= s && e <= y) {
			self_add(v, v);
			return;
		}
		push();
		l->range_add(x, y, v);
		r->range_add(x, y, v);
		pull();
	}

	int range_sum(int x, int y) {
		if (x > e || y < s) return 0;
		if (x <= s && e <= y) {
			return sum;
		}
		push();
		pull();
		return l->range_sum(x, y) + r->range_sum(x, y);
	}
};

signed main() {
	ios::sync_with_stdio(false); cin.tie(nullptr);
	int n,q;
	cin>>n>>q;
	JiRuYiSegTree st(1,n);
	for (int i = 1; i <= n; i++) {
		int x;cin>>x;
		st.range_add(i, i, x);
	}
	while(q--) {
		int op;cin>>op;
		if (op==1) {
			int l,r,v;cin>>l>>r>>v;
			st.chmin(l, r, v);
		}
		else {
			int l,r;cin>>l>>r;
			cout<<st.range_sum(l, r)<<"\n";
		}
	}
	
}