#include <bits/stdc++.h>
using namespace std;
const int sz = 1e5+5;
int main() {
	int n; cin >> n;
	int a[n]; for (int i = 0; i < n; i++) cin >> a[i];
	int dp[sz]; memset(dp, 0, sizeof(dp));
	for (int i = n-1; i >= 0; i--) {
		for (int x = 1; x*x <= a[i]; x++) {
			if (a[i]%x==0) {
				dp[a[i]] = max(dp[a[i]], dp[x]);
				dp[a[i]] = max(dp[a[i]], dp[a[i]/x]);
			}
		}
		dp[a[i]]++;
	}
	int ans = 0; for (int i = 0; i < sz; i++) ans = max(ans, dp[i]);
	cout << ans;
}