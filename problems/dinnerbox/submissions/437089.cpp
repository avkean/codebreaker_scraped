#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//typedef pair<pii,int>pi2;
typedef array<int,4>pi2;

pii dp[2005][10005];

void solve(){
	int n,a,b;
	cin >> n >> a >> b;
	
	pii arr[n];
	for(int x=0;x<n;x++){
		cin >> arr[x].first >> arr[x].second;
	}
	sort(arr,arr+n);
	
	dp[0][0]={0,a};
	
	for(int index=0;index<n;index++){
		for(int take=0;take<=b;take++){
			pii hold=dp[index][take];
			dp[index+1][take]=max(dp[index+1][take],hold);
			if(take+arr[index].second<=b)dp[index+1][take+arr[index].second]=max(dp[index+1][take+arr[index].second],{hold.first+1,hold.second});
			if(hold.second-arr[index].first>=0)dp[index+1][take]=max(dp[index+1][take],{hold.first+1,hold.second-arr[index].first});
		}
	}
	
	int best=0;
	for(int x=0;x<10005;x++){
		best=max(best,dp[n][x].first);
	}
	cout << best;
}	

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	while(t--){
		solve();
	}
}
