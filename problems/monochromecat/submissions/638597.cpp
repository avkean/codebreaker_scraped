#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
#include <cassert>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int ans=0, edges=0;
string s;
vector<bool> del;
vector<int> deg;
vector<vector<int> > graph;

bool dfs(int node, int par){
	bool res=(s[node]=='B');
	for (auto num:graph[node])if (num!=par)res&=dfs(num, node);
	return del[node]=res;
}

int dfs2(int node, int par){
	int mn1=0, mn2=0, w=0;
	for (auto num:graph[node])if (num!=par&&!del[num]){
		++edges;
		int res=dfs2(num, node);
		if (res<mn1)mn2=mn1, mn1=res;
		else if (res<mn2)mn2=res;
	}
	if (deg[node]%2)w=-2;
	ans=min(ans, mn1+mn2+w);
	return mn1+w;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, a, b, w=0;
	cin>>n;
	graph.resize(n+1);
	del.resize(n+1);
	deg.resize(n+1, 0);
	for (int i=1; i<n; ++i){
		cin>>a>>b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	cin>>s, s=" "+s;
	for (int i=1; i<=n; ++i)if (s[i]=='W')++w;
	if (w<2){
		cout<<w;
		return 0;
	}
	for (int i=1; i<=n; ++i)if (s[i]=='W'){
		dfs(i, -1);
		break;
	}
	for (int i=1; i<=n; ++i){
		if (del[i])for (auto num:graph[i])--deg[num];
		else deg[i]+=graph[i].size()+(s[i]=='W');
	}
	
	for (int i=1; i<=n; ++i)if (!del[i]){
		dfs2(i, -1);
		break;
	}
	for (int i=1; i<=n; ++i)if (!del[i])ans+=deg[i]%2;
	cout<<2*edges+ans;
}