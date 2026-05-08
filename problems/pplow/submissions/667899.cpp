#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	int x, y, n; cin >> x >> y >> n;
	int counts[x+1]; for (int i = 0; i < x+1; i++) counts[i] = 0;
	//value, range, delta
	vector<pair<pair<int,int>,pair<int,int>>> plow(2*n);
	for (int i = 0; i < n; i++) {
		int a, b, c, d; cin >> a >> b >> c >> d;
		plow[i] = {{b, 1},{a, c}};
		plow[n+i] = {{d+1, -1},{a, c}};
	}
	sort(plow.begin(), plow.end());
	int ans = 0;
	for (int i = 0; i < 2*n; i++) {
		for (int j = plow[i].second.first; j <= plow[i].second.second; j++) counts[j] += plow[i].first.second;
		int a = 0; for (int j = 1; j <= x; j++) {if (counts[j] > 0) a++;}

		if (i != 2*n-1) ans += a*(plow[i+1].first.first-plow[i].first.first);
		else ans += a;
	}
	cout << ans;
}