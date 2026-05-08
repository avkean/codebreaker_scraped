#include <bits/stdc++.h>
using namespace std;
 
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef pair<int,pii>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

void solve(){	
	int n,k;
	cin >> n >> k;
	
	pii arr[n+5];
	for(int x=0;x<=n;x++){
		cin >> arr[x].first >> arr[x].second;
	}
	
	int dp[n+5];
	dp[0]=0;
	deque<pii>d;
	d.push_back({0,0}); //index val
	int prefix[n+5];
	memset(prefix,0,sizeof(prefix));
	for(int x=1;x<=n;x++){
		prefix[x]=prefix[x-1]+abs(arr[x].first-arr[x-1].first)+abs(arr[x].second-arr[x-1].second);
		//cout << prefix[x] << " ";
	}
	//cout << "\n";
	
	for(int x=1;x<=n;x++){
		while(!d.empty()&&d.front().first<x-k) d.pop_front();
		dp[x]=d.front().second+prefix[x]+abs(arr[x].first-arr[0].first)+abs(arr[x].second-arr[0].second);
		while(!d.empty()&&d.back().second>dp[x]-prefix[x+1]+abs(arr[x+1].first-arr[0].first)+abs(arr[x+1].second-arr[0].second)) d.pop_back();
		d.push_back({x,dp[x]-prefix[x+1]+abs(arr[x+1].first-arr[0].first)+abs(arr[x+1].second-arr[0].second)});
		//cout << dp[x] << " ";
	}
	//cout << "\n";
	
	cout << dp[n];
}

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	//freopen("in.txt","r",stdin);
	//freopen("in.txt","w",stdout);
	int t=1;
	//cin >> t;	
	while(t--){
		solve(); 
	}
}
