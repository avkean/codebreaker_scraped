#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

int ans=LLONG_MAX/2, where, t=0;
vector<int> s;
vector<vector<int> > graph;

int dfs(int node, int par){
	int c=(s[node]*s[node]-s[node])/2, sum=t-s[node];
	for (auto num:graph[node]){
		if (num==par)continue;
		int temp=dfs(num, node);
		c+=(temp*temp-temp)/2;
		sum-=temp;
	}
	c+=(sum*sum-sum)/2;
	if (ans>c)ans=c, where=node;
	return t-sum;
}

int32_t main(){
	int n, a, b;
	cin>>n;
	s.resize(n+1);
	graph.resize(n+1);
	for (int i=1; i<=n; ++i)cin>>s[i], t+=s[i];
	for (int i=1; i<n; ++i){
		cin>>a>>b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	dfs(1, -1);
	cout<<where<<"\n"<<ans;
}