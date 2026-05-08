#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int ans = LLONG_MIN;
	int g;
	for (int i = 0; i < 3; i++) {
		cin >> g;
		ans = max(ans,g);
	}
	cout << ans;
}
