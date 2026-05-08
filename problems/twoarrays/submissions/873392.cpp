#include <bits/stdc++.h>
using namespace std;
#define int long long


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int n; cin >> n;
	vector<int> a(n); vector<int> b(n);
	int amax = LLONG_MIN; int bmin = LLONG_MAX;
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}
	for (int i = 0; i < n; i++) {
		cin >> b[i];
	}
	for (int i = 0; i < n; i++) {
		if (a[i] > b[i]) {
			swap(a[i],b[i]);
		}
		amax = max(amax,a[i]);
		bmin = min(bmin,b[i]);
	}
	int ans = 0;
	for (int i = 0; i < n; i++) {
		if (a[i] > b[i]) {
			ans += a[i] - b[i];
		} else {
			ans += b[i] - a[i];	
		}
	}
	ans += (amax-bmin > 0) ? 2 * (amax-bmin) : 0;
	cout << ans;
}	