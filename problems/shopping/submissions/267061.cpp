#include <bits/stdc++.h>
using namespace std;

#define int long long 
typedef pair<int,int> pii;

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n,d;
	cin >> n >> d;
	
	int dp[2][5005];
	memset(dp,0,sizeof(dp)); //dp is budget
	
	for(int x=0;x<n;x++){
		int X,S,A,B;
		cin >> X >> S >> A >> B;
		S--;
		//2k decomp 
		vector<int>decomp;
		
		for(int y=1;y<=S;y*=2){
			decomp.push_back(y);
			S-=y;
		}
		
		if(S) decomp.push_back(S);
		
		//pay A first
		for(int y=d;y>=0;y--){
			int target=y-A;
			if(target<0) continue;
			dp[1][y]=dp[0][target]+X;
		}
		
		for(auto it:decomp){
			for(int y=d;y>=0;y--){
				int stop=y-(it)*B-A;
				if(stop<0) break;
				int target=y-(it)*B;
				if(target<0) break;
				dp[1][y]=max(dp[1][y],dp[1][target]+X*it);
			}
		}

		for(int y=0;y<5005;y++){
			dp[0][y]=max(dp[0][y],dp[1][y]);
			dp[1][y]=0;
		}
	}
	
	int best=0;
	for(int x=0;x<=d;x++){
		best=max(best,dp[0][x]);
	}
	
	cout << best;
}

