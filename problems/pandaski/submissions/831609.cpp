#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
#define int long long

struct node {
	int s, e, m;
	vector<pair<int, int>> v;
	node* l, * r;

	node(int _s, int _e) : s(_s), e(_e), m((_s + _e) / 2) {
		if (s != e)
			l = new node(s, m),
			r = new node(m + 1, e);
	}

	void upd(int n, int y, int dp) {
		while (v.size() && v.back().second <= dp) v.pop_back();
		v.push_back({ y, dp });
		if (s == e) return;
		if (n <= m) l->upd(n, y, dp);
		else r->upd(n, y, dp);
	}

	int qry(int a, int b, int y) {
		if (b < s || a > e) return 0;
		if (a <= s && b >= e) {
			auto iter = lower_bound(v.begin(), v.end(), pair<int, int>(y, 0));
			if (iter == v.end()) return 0;
			return iter->second;
		}
		return max(l->qry(a, b, y), r->qry(a, b, y));
	}
} *root;

struct node1 {
	int s, e, m, v;
	node1* l, * r;

	node1(int _s, int _e) : s(_s), e(_e), m((_s + _e) / 2), v(0) {
		if (s != e)
			l = new node1(s, m),
			r = new node1(m + 1, e);
	}

	void upd(int n, int x) {
		if (s == e) {
			v = x;
			return;
		}
		if (n <= m) l->upd(n, x);
		else r->upd(n, x);
		v = max(l->v, r->v);
	}

	int qry(int a, int b) {
		if (b < s || a > e) return 0;
		if (a <= s && b >= e) return v;
		return max(l->qry(a, b), r->qry(a, b));
	}
} *root1;

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int N, H, a, b, c, d, uy = 0, ans = 0; cin >> N >> H;
	vector<int> did(H, 0);
	vector<pair<int, pair<int, pair<int, int>>>> vals;
	for (int i = 0; i < N; i++) {
		cin >> a >> b >> c >> d; a += 50000, b--;
		if (did[b]) uy = 1;
		did[b] = 1;
		vals.push_back({ b, {a, {c, d}} });
	}
	int E = vals[0].second.second.second;
	sort(vals.begin(), vals.end());
	if (uy) {
		root1 = new node1(0, 100000);
		vector<int> maxy(100001, -1);
		queue<int> things;
		int prevy = -1, prevx = -1000000, previ = 0, sS = 0;
		for (int i = 0; i < N; i++) things.push(i);
		for (int i = 0; i < N; i++) {
			if (vals[i].first == prevy && vals[i].second.first - prevx <= E) {
				prevx = vals[i].second.first;
				sS += vals[i].second.second.first;
				continue;
			}
			if (i == 0) {
				prevy = vals[i].first;
				prevx = vals[i].second.first;
				sS += vals[i].second.second.first;
				continue;
			}
			while (things.size() && vals[things.front()].first < prevy - E) {
				if (maxy[vals[things.front()].second.first] == vals[things.front()].first) root1->upd(vals[things.front()].second.first, 0);
				things.pop();
			}
			int res = root1->qry(vals[previ].second.first - E, vals[i - 1].second.first + E) + sS;
			ans = max(ans, res);
			for (int j = previ; j < i; j++) {
				root1->upd(vals[j].second.first, res);
				maxy[vals[j].second.first] = vals[j].first;
			}
			prevy = vals[i].first;
			prevx = vals[i].second.first;
			previ = i;
			sS = vals[i].second.second.first;
		}
		while (things.size() && vals[things.front()].first < prevy - E) {
			if (maxy[vals[things.front()].second.first] == vals[things.front()].first) root1->upd(vals[things.front()].second.first, 0);
			things.pop();
		}
		int res = root1->qry(vals[previ].second.first - E, vals[N - 1].second.first + E) + sS;
		ans = max(ans, res);
		cout << ans << '\n';
		return 0;
	}
	root = new node(0, 100000);
	for (int i = 0; i < N; i++) {
		int res = root->qry(vals[i].second.first - vals[i].second.second.second, vals[i].second.first + vals[i].second.second.second, vals[i].first - vals[i].second.second.second);
		res += vals[i].second.second.first;
		root->upd(vals[i].second.first, vals[i].first, res);
		ans = max(ans, res);
	}
	cout << ans << '\n';
}