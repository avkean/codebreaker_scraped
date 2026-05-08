#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
    
    int n, t; cin >> n >> t;
    vector<pair<int, int>> a(n); for (auto& x : a) cin >> x.first >> x.second;
    int m = 1, w = 0;
    for (auto& x : a) m = max(m, x.first), w = max(w, x.second);
    int r = t + m;
    vector<ll> d(r + 1, 4e18);
    vector<int> p(r + 1, -1), b(r + 1, -1);
    d[0] = 0;
    ll z = 1LL * w * t;
    unordered_map<ll, vector<pair<int, int>>> q;
    priority_queue<ll, vector<ll>, greater<ll>> h;
    q[0].push_back({0, 0});
    h.push(0);

    while (!h.empty()) {
        ll c = h.top();
        h.pop();
        auto it = q.find(c);
        if (it == q.end()) continue;
        auto& s = it->second;
        while (!s.empty()) {
            auto [u, e] = s.back();
            s.pop_back();
            if (e > t) continue;
            if (c != d[u]) continue;
			for (int i = 0; i < n; i++) {
				int v = a[i].first, w = a[i].second;
				int x = u + v;
				if (x < 0 || x > r) continue;
				if (d[x] > c + w) {
					d[x] = c + w;
					p[x] = u;
					b[x] = i;
					if (d[x] <= z) {
                        if (!q.count(d[x])) h.push(d[x]);
                        q[d[x]].push_back({x, e + 1});
                    }
				}
			}
        }
        if (s.empty()) q.erase(it);
    }
    vector<int> s;
    int u = t;
    while (u > 0) {
        s.push_back(b[u] + 1);
        u = p[u];
    }
    cout << s.size() << "\n";
    for (auto x : s) cout << x << ' ';
}
