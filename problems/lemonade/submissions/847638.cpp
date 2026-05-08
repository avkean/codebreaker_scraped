#include<bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, a, b) for (int i = a; i < b; i++)

vector<vector<int>> dp(105, vector<int>(100005, INT_MAX)); //for each drink, what is the lowest cost needed to reach a certain tastiness level

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int n,d; cin>>n>>d;
    vector<pair<int,int>> drinks(n+1); //cost,tastiness
    REP(i,1,n+1) cin>>drinks[i].first>>drinks[i].second;
    
    dp[0][0] = 0;
    REP(i,1,n+1) {
		dp[i][0] = 0;
		REP(t,1,100005) {
			if (t <= drinks[i].second) {
				dp[i][t] = min(drinks[i].first, dp[i-1][t]);
				continue;
			}
			dp[i][t] = min(dp[i-1][t-drinks[i].second]+drinks[i].first, dp[i-1][t]);
			if (dp[i][t] > d) break;
		}
		
	}
	int ans = 0;
	REP(t,1,100005) {
		if (dp[n][t] <= d) {
			ans = t;
		} else {
			break;
		}
	}
	cout<<ans;
	return 0;
       
}

