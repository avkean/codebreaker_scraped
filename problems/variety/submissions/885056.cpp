#include <bits/stdc++.h>
using namespace std;
#define int long long 
const int INF = 1e18;

int32_t main(){
	    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
int n,m,c;
cin>>n>>m>>c;
priority_queue<pair<int,int> , vector<pair<int,int>> ,greater<pair<int,int>>> pv;
vector<vector<pair<int,int>>> adjlist(n+1);
vector<int> cost(n+1,INF);
for(int i=1; i<n; i++){
	adjlist[i].push_back({i-1,0});
}
for(int i=0; i<m; i++){
	int a,b,x;
	cin>>a>>b>>x;
	int varcost=x+(b-a+1)*c;
	adjlist[a].push_back({b+1,varcost});
	//if 2-7 0-1
}
pv.push({0,0});
cost[0]=0;
while(!pv.empty()){
	auto[tc,d]=pv.top();
	pv.pop();
	if (cost[d] < tc ) continue;
	
	for (auto& link : adjlist[d]){
		auto [l,r] = link;
		//cout<<d<<endl;
		//cout<<l<<r<<endl;
		if (r+tc >= cost[l]) continue;
		cost[l] = r + tc;
		pv.push({cost[l],l});
	}
}

if (cost[n]==INF){
cout<<-1<<endl;
}else{
cout<<cost[n]-n*c<<endl;
}

}
