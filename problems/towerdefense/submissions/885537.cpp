#include <bits/stdc++.h>
using namespace std;
#define int long long 
const int INF = 1e18;



int32_t main(){
	    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
int n,edge;
cin>>n>>edge;
vector<vector<pair<int,int>>> adjlist(n);
priority_queue<pair<int,int> , vector<pair<int,int>> ,greater<pair<int,int>>> pv;	
for (int i=0; i<edge; i++){
	int a,b,c;
	cin>>a>>b>>c;
	adjlist[a].push_back({b,c});
}
//cout<<"a"<<endl;

vector<int> dp(n,0);
vector<int> dist(n,INF);
//int maxp=0;
//int ssp=INF;
pv.push({0,0});
dp[0]=1;
while (!pv.empty()){
	auto[d,u]=pv.top();
	pv.pop();
	if (d > dist[u]) continue;
		
		for (auto& link:adjlist[u]){
			auto [r,l] = link;
			//cout<<l<<" "<<r<<endl;
			if (d + l > dist[r]) continue;
			if (d + l == dist[r]){
				dp[r]+=dp[u];
				dp[r]=dp[r]%1000000007;
				continue;
			}
			dist[r] = d + l;
			dp[r]=dp[u];
			if (r==n-1) continue;
			pv.push({dist[r],r});
			
		}

}

cout<<dp[n-1]<<endl;

}
