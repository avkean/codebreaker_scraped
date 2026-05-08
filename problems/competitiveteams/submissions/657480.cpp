#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct DSU {
	int n;
	vector<int> p, sz;
	vector<pair<int, ll>> f;
	DSU(int n_) {
		n = n_;
		p.resize(n);
		sz.resize(n, 1);
		iota(p.begin(), p.end(), 0);
		f.push_back({1, n});
	}
	int root(int a) {
		if (p[a] != a) {
			p[a] = root(p[a]);
		}
		return p[a];
	}
	void join(int a, int b) {
		a = root(a);
		b = root(b);
		if (a != b) {
			auto it = lower_bound(f.begin(), f.end(), make_pair(sz[a], 0ll));
			it->second--;
			it = lower_bound(f.begin(), f.end(), make_pair(sz[b], 0ll));
			it->second--;
			if (sz[a] > sz[b]) {
				swap(a, b);
			}
			sz[b] += sz[a];
			p[a] = b;
			vector<pair<int, ll>> fn;
			bool done = 0;
			for (int i = 0; i < f.size(); i++) {
				if (f[i].first > sz[b] && !done) {
					fn.push_back({sz[b], 1});
					done = 1;
				}
				if (f[i].first == sz[b]) {
					f[i].second++;
					done = 1;
				}
				if (!f[i].second) {
					continue;
				}
				fn.push_back(f[i]);
			}
			if (!done) {
				fn.push_back({sz[b], 1});
			}
			f = fn;
		}
	}
};
 
int main() {
    cin.tie(0);
    ios::sync_with_stdio(0);
    int n, q;
    cin >> n >> q;
    DSU dsu(n);
    while (q--) {
		int t;
		cin >> t;
		if (t == 1) {
			int x, y;
			cin >> x >> y;
			x--; y--;
			dsu.join(x, y);
		}
		else {
			deque<pair<int, ll>> sfs;
			sfs.push_front(dsu.f.back());
			for (int i = dsu.f.size() - 2; i >= 0; i--) {
				sfs.push_front({dsu.f[i].first, dsu.f[i].second + sfs[0].second});
			}
			int c;
			cin >> c;
			if (!c) {
				cout << sfs[0].second * (sfs[0].second - 1) / 2 << "\n";
				continue;
			}
			ll ans = 0;
			int p = 0;
			for (int i = 0; i < dsu.f.size(); i++) {
				while (dsu.f[p].first < dsu.f[i].first + c) {
					p++;
					if (p == dsu.f.size()) {
						break;
					}
				}
				if (p == dsu.f.size()) {
					break;
				}
				ans += dsu.f[i].second * sfs[p].second;
			}
			cout << ans << "\n";
		}
	}
 
    return 0;
}
