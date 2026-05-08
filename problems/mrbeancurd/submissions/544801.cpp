#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	int n, k; cin >> n >> k;
	pair<int, int> a[k];
	for (int i = 0; i < k; i++) cin >> a[i].first >> a[i].second;
	
	int dp[n + 1], p[n + 1]; dp[0] = 0, p[0] = -1;
	for (int i = 1; i <= n; i++) {
		dp[i] = 1e9;
		for (int j = 0; j < k; j++) {
			int idx = max((long long) 0, i - a[j].first);
			int tmp = dp[idx] + a[j].second;
			if (tmp < dp[i]) dp[i] = tmp, p[i] = idx;
		}
	}
	
	if (dp[n] == 1e9) {
		cout << "Mr Beancurd is doomed!!!";
		return 0;
	}
	int cnt = 0, cur = n;
	while (cur != 0) cur = p[cur], cnt++;
	cout << dp[n] << ' ' << cnt;
}
