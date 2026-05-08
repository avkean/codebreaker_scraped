#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main(){
int h,w;
cin>>h>>w;
int dp[h][w];
int arr[h][w];
int dy[] = {-1,0,1};
for (int i=0; i<h; i++){
	for(int j=0; j<w; j++){
		cin>>arr[i][j];
		dp[i][j]=arr[i][j];
	}
}
for (int i=1; i<h; i++){
	for (int j=0; j<w; j++){
		for (int k=0; k<3; k++){
			int nh = i-1;
			int nw = j+dy[k];
			if (nw<0 || nw>=w) continue;
			dp[i][j]=max(dp[i][j],dp[nh][nw]+arr[i][j]);
		}
		//cout<<dp[i][j]<<" ";
	}
	//cout<<endl;
}
int mval=0;
for (int i=0; i<w; i++){
	mval=max(mval,dp[h-1][i]);
}
cout<<mval<<endl;
}