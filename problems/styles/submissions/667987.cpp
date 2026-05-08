#include <bits/stdc++.h>
using namespace std;
int dp[50][5005][1005];
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    memset(dp,-1,sizeof(dp));
    for(int i=0; i<50; i++){
		for(int x=0; x<5005; x++){
			for(int y=0; y<1005; y++){
				if(x==0) dp[i][x][y]=0;
				else{
					dp[i][x][y]=1e9;
					if(i) dp[i][x][y]=min(dp[i][x][y],dp[i-1][x][y]);
					if(x>=i+1&&y>=i*(i+1)/2) dp[i][x][y]=min(dp[i][x][y],dp[i][x-i-1][y-i*(i+1)/2]+x-i-1);
				}
			}
		}
	}
    int t;
    cin >> t;
    while(t--){
		int a,b;
		cin >> a >> b;
		int lo=0,hi=5000,mid;
		while(lo<hi){
			mid=(lo+hi+1)/2;
			//cout << mid << ' ' << a << ' ' << rec(49,mid,a) << '\n';
			if(dp[49][mid][a]<=b) lo=mid;
			else hi=mid-1;
		}
		cout << lo << '\n';
	}
} 
