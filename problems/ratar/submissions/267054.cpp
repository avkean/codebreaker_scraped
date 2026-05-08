#include <bits/stdc++.h>
using namespace std;

#define int long long 
typedef pair<int,int> pii;

int32_t main(){
	//ios::sync_with_stdio(0);
	//cin.tie(0);
	
	int n;
	cin >> n;
	
	int arr[n+5][n+5];
	
	for(int x=1;x<=n;x++){
		for(int y=1;y<=n;y++){
			cin >> arr[x][y];
		}
	}
	
	int dp[n+5][n+5];
	memset(dp,0,sizeof(dp));
	
	for(int x=1;x<=n;x++){
		for(int y=1;y<=n;y++){
			dp[x][y]=dp[x-1][y]+dp[x][y-1]-dp[x-1][y-1]+arr[x][y];
		}
	}
	
	int counter=0;
	
	for(int x=1;x<=n;x++){
		for(int y=1;y<=n;y++){
			//cout << x << " " << y << '\n';
			unordered_map<int,int>mp;
			unordered_map<int,int>mp2;
			
			for(int i=x;i>=1;i--){
				for(int j=y;j>=1;j--){
					int hold=dp[x][y]+dp[i-1][j-1]-dp[i-1][y]-dp[x][j-1];
					if(mp.find(hold)==mp.end()){
						mp[hold]=1;
					}
					else{
						mp[hold]++;
					}	
				}
			}
			
			for(int i=x;i>=1;i--){
				for(int j=y;j<=n;j++){
					int hold=dp[x][j]-dp[x][y-1]-dp[i-1][j]+dp[i-1][y-1];
					if(mp2.find(hold)==mp2.end()){
						mp2[hold]=1;
					}
					else{
						mp2[hold]++;
					}	
				}
			}
			
			//for(auto it:mp){
				//cout << it.first << " "  << it.second << "\n";
			//}
			//cout << " mp\n";
			
			//for(auto it:mp2){
				//cout << it.first << " " << it.second << "\n";
			//}
			//cout << " mp2\n";
					
			
			for(int i=x+1;i<=n;i++){
				for(int j=y-1;j>=1;j--){
					int hold=dp[i][y-1]-dp[x][y-1]-dp[i][j-1]+dp[x][j-1];
					if(mp2.find(hold)==mp2.end()) continue;
					counter+= mp2[hold];
				}
			}
			
			
			for(int i=x+1;i<=n;i++){
				for(int j=y+1;j<=n;j++){
					int hold=dp[i][j]-dp[x][j]-dp[i][y]+dp[x][y];
					if(mp.find(hold)==mp.end()) continue;
					counter+= mp[hold];
				}
			}
			
			//cout << counter << " counter\n";
		}
	}
	
	cout << counter;
}
