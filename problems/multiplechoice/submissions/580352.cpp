#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#define f first
#define s second
#define int long long
#define double long double
const double PI = acos(-1);

int n, best[200005];
vector<pair<int, int>> v[200005];
vector<pair<int, int>> hull[200005];
vector<tuple<double, int, int>> events;

int ori(pair<int, int> a, pair<int, int> b, pair<int, int> c) {
    double v = a.f*(b.s-c.s)+b.f*(c.s-a.s)+c.f*(a.s-b.s);
    if (v < 0) return -1;
    if (v > 0) return +1;
    return 0;
}

int32_t main() {
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	cin >> n; int ax = 0, ay = 0;
	for (int i = 0; i < n; i++) {
		int g; cin >> g;
		for (int j = 0; j < g; j++) {
			int a, b; cin >> a >> b;
			v[i].emplace_back(a, b);
		}
		
		pair<int, int> p0 = *min_element(v[i].begin(), v[i].end(), [](pair<int, int> a, pair<int, int> b) {
			return make_pair(a.s, a.f) < make_pair(b.s, b.f);
		});
		sort(v[i].begin(), v[i].end(), [&p0](const pair<int, int> &a, const pair<int, int> &b) {
			int o = ori(p0, a, b);
			if (o == 0)
				return (p0.f-a.f)*(p0.f-a.f) + (p0.s-a.s)*(p0.s-a.s)
					< (p0.f-b.f)*(p0.f-b.f) + (p0.s-b.s)*(p0.s-b.s);
			return o < 0;
		});

		for (int j = 0; j < g; j++) {
			while (hull[i].size() > 1 && ori(hull[i][hull[i].size() - 2], hull[i].back(), v[i][j]) >= 0)
				hull[i].pop_back();
			hull[i].push_back(v[i][j]);
		}
		
		int sz = hull[i].size();
		int mx = -1e18, c = -1;
		for (int j = 0; j < sz; j++) {
			if (hull[i][j].f > mx) {
				mx = hull[i][j].f;
				c = j;
			}
		}
		ax += hull[i][c].f, ay += hull[i][c].s;
		best[i] = c;

		for (int j = 0; j < sz; j++) {
			auto p1 = hull[i][j];
			auto p2 = hull[i][(j - 1 + sz) % sz];
			int dx = p2.f - p1.f, dy = p2.s - p1.s;
			double angle = atan2(dy, dx) - PI / 2;
			if (angle < 0) angle += 2 * PI;
			if (angle >= 2 * PI) angle -= 2 * PI;
			double cx = cosl(angle + 1e-9), cy = sinl(angle + 1e-9);
			double d1 = p1.f * cx + p1.s * cy;
			double d2 = p2.f * cx + p2.s * cy;
			events.push_back({angle, i, (d2 > d1 ? (j - 1 + sz) % sz : j)});
		}
	}

	sort(events.begin(), events.end());
	int ans = ax * ax + ay * ay;
	for (auto &[angle, g, i] : events) {
		ax -= hull[g][best[g]].f, ay -= hull[g][best[g]].s;
		ax += hull[g][i].f, ay += hull[g][i].s;
		best[g] = i;
		ans = max(ans, ax * ax + ay * ay);
	}
	
	cout << ans;
}
