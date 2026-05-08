#include <bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m; cin >> n >> m;
	vector<long long> a(n);
	for (int i = 0; i < n; i++) cin >> a[i];

	vector<int> b(n, -1);
	for (int i = 0; i < m; i++) {
		int l, r;
		cin >> l >> r;
		l--; r--;
		b[l] = max(b[l], r);
	}

	vector<int> c(n, -1);
	for (int i = 0; i < n; i++) {
		if (i == 0) c[i] = b[i];
		else c[i] = max(c[i - 1], b[i]);
	}

	unordered_map<long long, vector<int>> d;
	d.reserve(n * 2);
	for (int i = 0; i < n; i++) d[a[i]].push_back(i);

	vector<int> e(n + 1, 0);
	vector<pair<int, int>> f;
	f.reserve(n);
	for (auto &g : d) {
		const vector<int> &h = g.second;
		int sz = (int)h.size();
		vector<int> j(sz + 1, 0);
		int k = 0;
		for (int l = 0; l < sz; ++l) {
			if (k < l) k = l;
			while (k + 1 < sz && c[h[l]] >= h[k + 1]) ++k;
			if (k > l) {
				if (k - l >= 2) {
					++j[l + 1];
					--j[k];
				}
				f.emplace_back(h[l], h[k]);
			}
		}
		int m1 = 0;
		for (int l = 0; l < sz; ++l) {
			m1 += j[l];
			if (m1 > 0) ++e[h[l]];
		}
	}

	if (f.empty()) {
		cout << 0 << '\n';
		return 0;
	}

	vector<char> o(n, 0);
	int p = 0;
	for (int i = 0; i < n; ++i) {
		if (e[i] > 0) {
			o[i] = 1;
			++p;
		}
	}

	int q = (int)f.size();
	vector<vector<int>> r(n);
	for (int s = 0; s < q; ++s) {
		int t = f[s].first, u = f[s].second;
		r[t].push_back(s);
		r[u].push_back(s);
	}

	vector<int> v(q, 0);
	int w = 0;
	int x = 0;
	int y = n;
	for (int z = 0, aa = 0; z < n; ++z) {
		if (o[z]) ++x;
		for (int ab : r[z]) {
			if (v[ab] == 0) ++w;
			++v[ab];
		}
		while (aa <= z && x == p && w == q) {
			y = min(y, z - aa + 1);
			if (o[aa]) --x;
			for (int ab : r[aa]) {
				--v[ab];
				if (v[ab] == 0) --w;
			}
			++aa;
		}
	}

	cout << y << '\n';
}
