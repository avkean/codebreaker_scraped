#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INT_MAX LONG_LONG_MAX
#define INT_MIN LONG_LONG_MIN
#define pii pair<int, int>
#define endl "\n"

int a[2005];
int dp[2005];
int best(int v) {
	if (dp[v] != -1) return dp[v];
	if (v == 0) return dp[v] = 1;
	int b = 0;
	for (int i=0; i<v; i++) {
		if ((a[i] & a[v]) == 0) {
			b = max(b, best(i));
		}
	}
	return dp[v] = b + 1;
}

int32_t main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    
    int n;
    cin >> n;
    for (int i=0; i<n; i++) {
    	cin >> a[i];
    }
    fill(dp, dp+n, -1);
    for (int j=n-1; j>=0; j--) {
    	best(j);
    }
	cout << *max_element(dp, dp+n);
}
 
