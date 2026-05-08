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

vector<bool> vect;
vector<int> subtree;
vector<vector<int> > graph, mx, mn;

void dfs(int node, int par){
	mx[node][vect[node]]=mn[node][vect[node]]=1;
	for (auto num:graph[node])if (num!=par){
		dfs(num, node);
		vector<int> temp=mx[node];
		for (int i=0; i<=subtree[node]; ++i)for (int j=0; j<=subtree[num]; ++j){
			temp[i+j]=max(temp[i+j], mx[node][i]+mx[num][j]);
		}
		mx[node]=temp;
		temp=mn[node];
		for (int i=0; i<=subtree[node]; ++i)for (int j=0; j<=subtree[num]; ++j){
			temp[i+j]=min(temp[i+j], mn[node][i]+mn[num][j]);
		}
		mn[node]=temp;
		subtree[node]+=subtree[num];
	}
}
 
int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, a, b, q;
	cin>>n;
	vect.resize(n+1);
	graph.resize(n+1);
	subtree.resize(n+1, 1);
	mx.resize(n+1, vector<int>(n+1, LLONG_MIN/2));
	mn.resize(n+1, vector<int>(n+1, LLONG_MAX/2));
	for (int i=1; i<=n; ++i)cin>>a, vect[i]=a;
	for (int i=1; i<n; ++i){
		cin>>a>>b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	dfs(1, 0);
	vector<vector<bool> > ans(n+1, vector<bool>(n+1, 0));
	ans[0][0]=1;
	for (int i=1; i<=n; ++i)for (int j=0; j<=n; ++j)for (int l=mn[i][j]; l<=mx[i][j]; ++l){
		ans[l][j]=1;
	}
	cin>>q;
	while (q--){
		cin>>a>>b;
		cout<<(ans[a][b]?"YES\n":"NO\n");
	}
}
