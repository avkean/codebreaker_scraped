#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>

int t[1001];
int c[1001];

int dp[1001][10001]; //up to ith day total time j

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int n,e,k,x; cin>>n>>e>>k>>x; //capacity at time j = e+j*k
	for(int i=1; i<=n; i++) cin>>t[i];
	for(int i=1; i<=n; i++) cin>>c[i];
	
	for(int i=0; i<=n; i++) for(int j=0; j<10001; j++) dp[i][j] = -1;
	
	for(int i=0; i<n; i++) for(int j=0; j<10001; j++){
		if(j == 0) dp[i][j] = e;
		if(dp[i][j] == -1) continue;
		int energy = dp[i][j];
		for(int y=0; y<=t[i+1]; y++){ //every poss amt of time on next gf
			if(energy >= c[i+1]*y){
				int ttime = j+y;
				int cap = ttime*k+e;
				int new_energy = min(energy-(c[i+1]*y)+x, cap);
				dp[i+1][ttime] = max(dp[i+1][ttime], new_energy);
			}
		}
	}
	
	int ans=0;
	for(int i=0; i<10001; i++) if(dp[n][i] != -1) ans = i;
	cout<<ans;
	
	return 0;
}
