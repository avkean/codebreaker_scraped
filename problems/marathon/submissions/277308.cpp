#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
typedef pair<int,int>pii;

int n,e,s,b;
vector<pii>adj[10005];
pii arr[10005];
int memo[10005][105][105];

int dp(int index, int speed, int rest){
	if(index==n+1) return 0;
	if(memo[index][speed][rest]!=-1) return memo[index][speed][rest];
	int ans=LONG_LONG_MAX/3;
	for(auto it:adj[index]){
		int speed2=index==0?speed:max(1LL,speed-1);
		int speed3=min(s,speed+arr[index].first);
		ans=min(ans,dp(it.first,speed2,rest)+(it.second/speed2));
		if(rest<b&&index!=0){
			ans=min(ans,dp(it.first,speed3,rest+1)+arr[index].second+(it.second/speed3));
		}
	}
	return memo[index][speed][rest]=ans;
}


int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	cin >> n >> e >> s >> b;
	
	for(int x=1;x<=n;x++){
		cin >> arr[x].first;
	}
	
	for(int x=1;x<=n;x++){
		cin >> arr[x].second;
	}
	
	int temp,temp2,temp3;
	for(int x=0;x<e;x++){
		cin >> temp >> temp2 >> temp3;
		adj[temp].push_back({temp2,temp3});
	}
	memset(memo,-1,sizeof(memo));
	cout << dp(0,s,0);
	
	
}
