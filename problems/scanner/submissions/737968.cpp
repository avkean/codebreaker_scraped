#include <bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
vi arr[5005];
int dp[2][5005];
const int INF = LLONG_MAX;
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,c,ans = INF;
    cin >> n >> c;
    for(int i=0;i<c;i++) {
		string s;
		cin >> s;
		for(int j=0;j<n;j++) {
			if(s[j]=='1') arr[j].push_back(i);
		}
	}
	
	for(int i=1;i<n;i++) {
		fill(dp[1], dp[1]+c, INF);
		int idx=0, sz = arr[i-1].size(), best = INF;
		
		for(int k : arr[i]) {
			while(idx < sz && arr[i-1][idx] <= k) {
				best = min(best, dp[0][arr[i-1][idx]] - arr[i-1][idx]);
				idx++;
			}
			if(best < INF) dp[1][k] = min(dp[1][k],best + k);
		}
		best = INF; idx = sz-1;
		for(int t = (int)arr[i].size()-1; t>=0; t--) {
			int k = arr[i][t];
			while(idx>=0 && arr[i-1][idx]>=k) {
				best = min(best, dp[0][arr[i-1][idx]]+arr[i-1][idx]);
				idx--;
			}
			if(best < INF) dp[1][k] = min(dp[1][k], best-k);
		}
		swap(dp[1], dp[0]);
	}
	for(int j:arr[n-1]) ans = min(ans, dp[0][j]);
	cout << ans;
    return 0;
}
