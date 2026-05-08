#include <bits/stdc++.h>
using namespace std;



int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
	
	long long n;cin >> n;
	vector<vector<long long>> dates(n+1);
	for(int i = 1;i<=n;i++){
		long long m,r,t;cin >> m >> r >> t;
		dates[i] = {m,r,t};
	}
	long long M,R;cin >> M >>R;
	vector<vector<vector<pair<long long,long long>>>> dp(n+5,vector<vector<pair<long long,long long>>>(M+5,vector<pair<long long,long long>>(R+5,{LLONG_MIN,LLONG_MAX})));
	//dp[i][j][k] = {max number of dates he can get at index i with j money and r reputation
	dp[0][0][0] = {0,0};
	for(int i = 1;i<=n;i++){
		for(int j = 0;j<=M;j++){
			for(int k = 0;k<=R;k++){
				//choose this date 
				if (j-dates[i][0] >= 0 && k-dates[i][1] >= 0 && dp[i][j][k].first < dp[i-1][j-dates[i][0]][k-dates[i][1]].first + 1 && dp[i-1][j-dates[i][0]][k-dates[i][1]].first!= LLONG_MIN){
					dp[i][j][k].first = max(dp[i][j][k].first,dp[i-1][j-dates[i][0]][k-dates[i][1]].first + 1);
					dp[i][j][k].second = dp[i-1][j-dates[i][0]][k-dates[i][1]].second + dates[i][2];
				}
				else if (j-dates[i][0] >= 0 && k-dates[i][1] >= 0 && dp[i][j][k].first ==  dp[i-1][j-dates[i][0]][k-dates[i][1]].first + 1 && dp[i-1][j-dates[i][0]][k-dates[i][1]].second != LLONG_MAX){
					dp[i][j][k].second = min(dp[i][j][k].second, dp[i-1][j-dates[i][0]][k-dates[i][1]].second + dates[i][2]);
				}
			
				//don't choose this date
				if (dp[i][j][k].first < dp[i-1][j][k].first){
					dp[i][j][k].first = dp[i-1][j][k].first;
					dp[i][j][k].second = dp[i-1][j][k].second;
				}
				else if (dp[i][j][k].first == dp[i-1][j][k].first){
					dp[i][j][k].second = min(dp[i][j][k].second, dp[i-1][j][k].second);
				}
			}
		}
	}
	long long bestCount = 0;
	long long bestTime = LLONG_MAX;
	for (int j = 0; j <= M; j++) {
		for (int k = 0; k <= R; k++) {
			if (dp[n][j][k].first > bestCount) {
				bestCount = dp[n][j][k].first;
				bestTime = dp[n][j][k].second;
			}
			else if (dp[n][j][k].first == bestCount) {
				// same # girlfriends, see if we can get a smaller time
				bestTime = min(bestTime, dp[n][j][k].second);
			}
		}
	}

	// Now bestCount/bestTime represent the optimal answer
	cout << bestCount << " " << bestTime << "\n";

}
	
	