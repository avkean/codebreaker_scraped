#include <bits/stdc++.h>
using namespace std;
#define int long long
#pragma GCC optimize("O3")

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int n, h; cin >> n >> h;
	int a[n], sum = 0;
	for (int i = 0; i < n; i++) cin >> a[i];
	for (int i = 0; i < n; i++) {
		sum += a[i];
		if (sum <= -h) {
			cout << "Run!";
			return 0;
		}
	}
	if (sum >= 0) cout << "Safe";
	else cout << "Run!";
	return 0;
}
