#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;
	vector<int> a(n);
	int mx = 0;
	for (int i = 0; i < n; i++) cin >> a[i], mx = max(mx, a[i]);

	vector<vector<int>> b(mx + 1);
	for (int i = 0; i < n; i++) {
		if (a[i] < 1 || a[i] > mx) { cout << "No\n"; return 0; }
		b[a[i]].push_back(i);
	}

	int c = (mx + 2) / 2;                 // minimum A value (center A)
	int need_center = 1 + (mx % 2 == 0);  // mx odd -> 1 center, mx even -> 2 centers

	// single compact validity sweep
	if ((int)b[c].size() != need_center) { cout << "No\n"; return 0; }
	for (int i = 1; i < c; i++) if (!b[i].empty()) { cout << "No\n"; return 0; }
	for (int i = c + 1; i <= mx; i++) if ((int)b[i].size() < 2) { cout << "No\n"; return 0; }

	auto pop = [&](int val){
		int u = b[val].back();
		b[val].pop_back();
		return u;
	};

	vector<pair<int,int>> edges;
	vector<int> anchor(mx + 1, -1);

	int L, R;
	if (need_center == 1) {
		L = R = pop(c);
		anchor[c] = L;
	} else {
		int x = pop(c), y = pop(c);
		edges.push_back({x, y});
		L = x; R = y;
		anchor[c] = x;
	}

	// build diameter and anchors
	for (int i = c + 1; i <= mx; i++) {
		int u = pop(i), v = pop(i);
		edges.push_back({u, L});
		edges.push_back({v, R});
		L = u; R = v;
		anchor[i] = u; // any node with A=i works
	}

	// attach leftovers
	for (int i = c + 1; i <= mx; i++) {
		while (!b[i].empty()) edges.push_back({pop(i), anchor[i - 1]});
	}

	if ((int)edges.size() != n - 1) { cout << "No\n"; return 0; }

	cout << "Yes\n";
	for (auto [x, y] : edges) cout << x << " " << y << "\n";
}