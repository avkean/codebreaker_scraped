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

int n, ban;
vector<long double> dp;
vector<vector<int> > graph;

long double dfs(int node){
	if (node==n)return 0.0;
	if (dp[node]!=-1)return dp[node];
	long double res=0, sz=graph[node].size();
	for (auto num:graph[node])res+=dfs(num)+1.0;
	if (node==ban){
		--sz;
		long double mx=0.0;
		for (auto num:graph[node])mx=max(mx, dfs(num)+1.0);
		res-=mx;
	}
	if (!res)return dp[node]=n*n*n;
	return dp[node]=res/sz;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int m, a, b;
	cin>>n>>m;
	long double ans=n*n*n;
	graph.resize(n+1);
	for (int i=0; i<m; ++i)cin>>a>>b, graph[a].pb(b);
	for (ban=0; ban<=n; ++ban){
		dp.assign(n+1, -1);
		ans=min(ans, dfs(1));
	}
	cout<<fixed<<setprecision(7)<<ans;
}