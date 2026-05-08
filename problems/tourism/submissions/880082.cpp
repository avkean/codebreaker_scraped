#include <bits/stdc++.h>
using namespace std;
#define int long long
#pragma GCC optimize("O3")

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int n, m; cin >> n >> m;
	int x[n + 1]; for (int i = 1; i <= n; i++) cin >> x[i];
	sort(x + 1, x + n + 1);
	int dist = x[n];
	int y, h, t;
	for (int i = 1; i <= m; i++) {
		cin >> y >> h >> t;
		if (y + h >= x[n] and x[n] - y > t) {
			dist = min(dist, y + t);
		}
	}
	cout << dist;
	return 0;
}
