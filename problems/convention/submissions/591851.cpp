#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int32_t main() {
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	int n, m, k; cin >> n >> m >> k;
	int a[n]; for (int i = 0; i < n; i++) cin >> a[i];
	sort(a, a + n);
	
	int l = 0, r = 1e9, ans;
	while (l <= r) {
		int md = (l + r) / 2;
		int cnt = 1, p = a[0], c = 1;
		for (int i = 1; i < n; i++) {
			c++;
			if (a[i] - p > md || c == k + 1) {
				p = a[i], cnt++, c = 1;
			}
		}
		if (cnt <= m) ans = md, r = md - 1;
		else l = md + 1;
	}
	cout << ans;
}
