#include <bits/stdc++.h>
using namespace std;
#define int long long

const int INF = 1e18;

struct LazySegmentTree {
	int n;
	vector<int> tree;
	vector<int> lazy;
	vector<bool> has_lazy;
	int neutral;
	int merge(int a, int b) {
		return min(a, b);
	}
	void apply(int node, int start, int end, int val) {
		tree[node] += val;
		lazy[node] += val;
		has_lazy[node] = true;
	}
	LazySegmentTree(int size, int neutral_element) {
		n = size;
		neutral = neutral_element;
		tree.assign(4 * n, neutral);
		lazy.assign(4 * n, 0);
		has_lazy.assign(4 * n, false);
	}
	void push_down(int node, int start, int end) {
		if (!has_lazy[node]) return;
		int mid = (start + end) / 2;
		apply(2 * node, start, mid, lazy[node]);
		apply(2 * node + 1, mid + 1, end, lazy[node]);
		lazy[node] = 0;
		has_lazy[node] = false;
	}
	void update(int node, int start, int end, int l, int r, int val) {
		if (r < start || end < l) {
			return;
		}
		if (l <= start && end <= r) {
			apply(node, start, end, val);
			return;
		}
		push_down(node, start, end);
		int mid = (start + end) / 2;
		update(2 * node, start, mid, l, r, val);
		update(2 * node + 1, mid + 1, end, l, r, val);
		tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
	}
	void update(int l, int r, int val) {
		update(1, 0, n - 1, l, r, val);
	}
	void point_set(int node, int start, int end, int pos, int val) {
		if (start == end) {
			tree[node] = val;
			lazy[node] = 0;
			has_lazy[node] = false;
			return;
		}
		push_down(node, start, end);
		int mid = (start + end) / 2;
		if (pos <= mid)
			point_set(2 * node, start, mid, pos, val);
		else
			point_set(2 * node + 1, mid + 1, end, pos, val);
		tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
	}
	void point_set(int pos, int val) {
		point_set(1, 0, n - 1, pos, val);
	}
	int query(int node, int start, int end, int l, int r) {
		if (r < start || end < l) {
			return neutral;
		}
		if (l <= start && end <= r) {
			return tree[node];
		}
		push_down(node, start, end);
		int mid = (start + end) / 2;
		int p1 = query(2 * node, start, mid, l, r);
		int p2 = query(2 * node + 1, mid + 1, end, l, r);
		return merge(p1, p2);
	}
	int query(int l, int r) {
		return query(1, 0, n - 1, l, r);
	}
};

signed main()
{
	int n, m, l = 0;
	cin >> n >> m;
	vector<int> h(n), dp(n + 1, INF), pref(n + 1, 0);

	for (int i = 0; i < n; i++)
	{
		cin >> h[i];
	}
	for (int i = 0; i < n; i++)
	{
		pref[i + 1] = pref[i] + h[i];
	}

	LazySegmentTree seg(n + 1, INF);
	dp[0] = 0;
	seg.point_set(0, 0);

	struct Entry { int idx, lo, best; };
	deque<Entry> st;
	multiset<int> bests;

	for (int i = 0; i < n; i++)
	{
		while (pref[i + 1] - pref[l] > m)
		{
			l++;
		}
		while (!st.empty())
		{
			if (st.front().idx < l)
			{
				bests.erase(bests.find(st.front().best));
				st.pop_front();
			}
			else
			{
				break;
			}
		}
		if (!st.empty() and st.front().lo < l)
		{
			bests.erase(bests.find(st.front().best));
			st.front().lo = l;
			st.front().best = seg.query(l, st.front().idx) + h[st.front().idx];
			bests.insert(st.front().best);
		}
		int lo = i;
		while (!st.empty())
		{
			if (h[st.back().idx] <= h[i])
			{
				lo = st.back().lo;
				bests.erase(bests.find(st.back().best));
				st.pop_back();
			}
			else
			{
				break;
			}
		}
		lo = max(lo, l);
		int b = seg.query(lo, i) + h[i];
		st.push_back({i, lo, b});
		bests.insert(b);
		dp[i + 1] = *bests.begin();
		seg.point_set(i + 1, dp[i + 1]);
	}
	cout << dp[n] << endl;
}