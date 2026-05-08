#include<bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, a, b) for (int i = a; i < b; i++)

vector<map<vector<int>,int>> dp(1005);

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int n,m; cin>>n>>m;
    
    dp[0][vector<int>()] = 0;
    
    REP(i,1,m+1) {
		int a,b; cin>>a>>b;
		vector<int> ducks(b);
		REP(j,0,b) cin>>ducks[j];
		dp[i] = dp[i-1];
		for (auto& [key, value] : dp[i-1]) {
			//if ducks is a subset of key, continue
			vector<int> newvec = key;
			REP(i,0,b) {
				if (find(key.begin(),key.end(),ducks[i]) == key.end()) newvec.push_back(ducks[i]);
			}
			sort(newvec.begin(),newvec.end());
			if (newvec == key) continue;
			if (dp[i].find(newvec) == dp[i].end()) dp[i][newvec] = value + a;
			else dp[i][newvec] = min(dp[i][newvec], value + a);
		}

		
	}
	int ans = LLONG_MAX;
	for (auto& [key, value] : dp[m]) {
		if (key.size() == n) ans = min(ans,value);
	}
	if (ans == LLONG_MAX) cout<<-1;
	else cout<<ans;
	
    
       
}

