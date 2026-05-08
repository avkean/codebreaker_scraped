#include <bits/stdc++.h>
using namespace std;
	
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,3>pi2;

vector<pii>adj[1000005];

void solve(){	
	int n;
	cin >> n;
	
	int temp,temp2,temp3;
	for(int x=0;x<n;x++){
		cin >> temp >> temp2 >> temp3;
		adj[temp2].push_back({temp,temp3});
	}
	
	int dp[1000005];
	memset(dp,0,sizeof(dp));
	for(int x=1;x<=1000000;x++){
		for(auto it:adj[x]){
			dp[x]=max(dp[x],dp[it.first-1]+it.second);
		}
		dp[x]=max(dp[x],dp[x-1]);
	}
	cout << dp[1000000];
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","r",stdin);
	while(t--){
		solve();
	}
}
