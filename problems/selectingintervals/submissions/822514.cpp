#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
#define all(x) (x).begin(),(x).end()

int arr[1501],pre[1501];
int en[1501];
int dp[1501][1501];

int32_t main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int n,s,m,k;cin>>n>>s>>m>>k;
	for(int i=1;i<=n;i++)cin>>arr[i];
	vector<pair<int,int>>v;
	v.pb({0,0});
	for(int i=0;i<s;i++){
		int a,b;cin>>a>>b;
		if(en[b]==0)en[b]=a;
		else en[b]=min(en[b],a);
	}
	for(int i=1;i<=n;i++){
		if(en[i]){
			while(!v.empty()&&v.back().first>=en[i]){
				v.pop_back();
			}
			v.pb({en[i],i});
		}
	}
	int maxv=(int)v.size()-1;
	int low=0;int high=1000000001;
	while(high-low>1){
		int mid=(high+low)/2;
		for(int i=1;i<=n;i++){
			if(arr[i]<=mid)pre[i]=1;
			else pre[i]=0;
			pre[i]+=pre[i-1];
		}
		int cur=0;
		int ans=0;
		for(int i=1;i<=maxv;i++){
			while(v[cur].second<v[i].first)cur++;
			for(int j=1;j<=m;j++){
				dp[i][j]=dp[cur-1][j];
				dp[i][j]=max(dp[cur-1][j],dp[cur-1][j-1]+pre[v[i].second]-pre[v[i].first-1]);
				ans=max(ans,dp[i][j]);
			}
			if(cur!=i){
				for(int j=1;j<=m;j++){
					dp[i][j]=max({dp[i][j],dp[cur][j],dp[cur][j-1]+pre[v[i].second]-pre[v[cur].second]});
					ans=max(ans,dp[i][j]);
				}
			}
		}
		if(ans>=k)high=mid;
		else low=mid;
	}
	if(high==1000000001)cout<<-1<<'\n';
	else cout<<high<<'\n';
}

