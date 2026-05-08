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

int k;
vector<int> subtree, dsu, c;
vector<vector<int> > dp, graph;

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

void merge(int a, int b){
	a=fp(a), b=fp(b);
	if (a==b)return;
	dsu[a]=b;
	c[b]+=c[a];
}

void dfs(int node, int par){
	dp[node].resize(k+1, 0);
	dp[node][0]=c[node];
	vector<int> temp=dp[node];
	for (auto num:graph[node])if (fp(num)!=par){
		int a=fp(num);
		dfs(a, node);
		for (int i=0; i<=subtree[node]; ++i)for (int j=0; j<=subtree[a]; ++j)if (i+j+1<=k)temp[i+j+1]=max(temp[i+j+1], dp[node][i]+dp[a][j]);
		dp[node]=temp;
		subtree[node]+=subtree[a];
	}
}
 
int32_t main(){
	int n, l, u, a, b;
	cin>>n>>k>>l>>u;
	graph.resize(n);
	subtree.resize(n, 1);
	dsu.resize(n, -1);
	c.resize(n, 1);
	dp.resize(n);
	vector<pii> temp(l);
	for (int i=0; i<l; ++i)cin>>temp[i].fi>>temp[i].se;
	while (u--){
		cin>>a>>b;
		merge(a, b);
	}
	for (auto a:temp){
		graph[fp(a.fi)].pb(fp(a.se));
		graph[fp(a.se)].pb(fp(a.fi));
	}
	dfs(fp(0), -1);
	cout<<*max_element(dp[fp(0)].begin(), dp[fp(0)].end());
}
