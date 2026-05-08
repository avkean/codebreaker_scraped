#include <bits/stdc++.h>
using namespace std;

struct Item {
	long long a, b;
};
struct Node {
	long long cnt = 0, sum = 0;
};

int n, m;
vector<Item> arr;
vector<long long> vals;
vector<Node> seg;

void update(int idx, int l, int r, int pos, int delta) {
	if (l == r) {
		seg[idx].cnt += delta;
		seg[idx].sum += vals[l] * delta;
		return;
	}
	int mid = (l + r) / 2;
	if (pos <= mid) update(idx * 2, l, mid, pos, delta);
	else update(idx * 2 + 1, mid + 1, r, pos, delta);
	seg[idx].cnt = seg[idx * 2].cnt + seg[idx * 2 + 1].cnt;
	seg[idx].sum = seg[idx * 2].sum + seg[idx * 2 + 1].sum;
}

long long query_top(int idx, int l, int r, int need) {
	if (need == 0 || seg[idx].cnt == 0) return 0;
	if (l == r) {
		return vals[l] * min((long long)need, seg[idx].cnt);
	}
	int mid = (l + r) / 2;
	long long right_cnt = seg[idx * 2 + 1].cnt;
	if (right_cnt >= need)
		return query_top(idx * 2 + 1, mid + 1, r, need);
	else
		return seg[idx * 2 + 1].sum + query_top(idx * 2, l, mid, need - right_cnt);
}

int cura, curb;
long long val = 0, ans = LLONG_MIN;
vector<int> coord;

int getPos(long long x) {
	return lower_bound(vals.begin(), vals.end(), x) - vals.begin();
}

void insert_val(long long v) {
	int pos = getPos(v);
	update(1, 0, (int)vals.size() - 1, pos, 1);
	val = query_top(1, 0, (int)vals.size() - 1, m);
}

void remove_val(long long v) {
	int pos = getPos(v);
	update(1, 0, (int)vals.size() - 1, pos, -1);
	val = query_top(1, 0, (int)vals.size() - 1, m);
}

void move_window(int a, int b) {
	if (cura > b || curb < a) {
		cura = a;
		curb = a - 1;
		fill(seg.begin(), seg.end(), Node());
		val = 0;
	}
	while (cura > a) insert_val(arr[--cura].a);
	while (curb < b) insert_val(arr[++curb].a);
	while (cura < a) remove_val(arr[cura++].a);
	while (curb > b) remove_val(arr[curb--].a);
}

void solve(int l, int r, int optL, int optR) {
	if (l > r) return;
	int mid = (l + r) / 2;
	pair<long long, int> best = {LLONG_MIN, -1};
	for (int i = min(optR, mid - m - 1); i >= optL; i--) {
		move_window(i + 1, mid - 1);
		long long score = val + arr[i].a + arr[mid].a - 2LL * (arr[mid].b - arr[i].b);
		if (score >= best.first) best = {score, i};
		ans = max(ans, score);
	}
	if (mid < m + 1) best.second = 0;
	if (best.second == -1) return;
	solve(l, mid - 1, optL, best.second);
	solve(mid + 1, r, best.second, optR);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cin >> n >> m;
	m -= 2;
	arr.resize(n);
	for (int i = 0; i < n; i++) cin >> arr[i].a >> arr[i].b;
	sort(arr.begin(), arr.end(), [](auto &x, auto &y) { return x.b < y.b; });

	// 坐标压缩
	vals.reserve(n);
	for (auto &x : arr) vals.push_back(x.a);
	sort(vals.begin(), vals.end());
	vals.erase(unique(vals.begin(), vals.end()), vals.end());
	seg.resize(vals.size() * 4);

	cura = 0; curb = -1;
	solve(0, n - 1, 0, n - 1);
	cout << ans << '\n';
}
