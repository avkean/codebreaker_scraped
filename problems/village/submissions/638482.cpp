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

int mxans=0, mnans=0, n, counter=-1;
vector<int> sz, in, rev, mnres;
vector<vector<int> > graph;

void dfs(int node, int par){
	sz[node]=1;
	for (auto num:graph[node])if (num!=par)dfs(num, node), sz[node]+=sz[num];
}

int find_centroid(int node, int par){
	for (auto num:graph[node])if (num!=par&&sz[num]>n/2)return find_centroid(num, node);
	return node;
}

void dfsmx(int node, int par){
	in[node]=++counter;
	rev[counter]=node;
	sz[node]=1;
	for (auto num:graph[node])if (num!=par)dfsmx(num, node), sz[node]+=sz[num], mxans+=2*min(sz[num], n-sz[num]);
}

void dfsmn(int node, int par){
	for (auto num:graph[node])if (num!=par)dfsmn(num, node);
	if (par!=-1&&mnres[node]==node)swap(mnres[node], mnres[par]), mnans+=2;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int a, b;
	cin>>n;
	sz.resize(n+1);
	graph.resize(n+1);
	in.resize(n+1);
	rev.resize(n+1);
	mnres.resize(n+1);
	for (int i=1; i<=n; ++i)mnres[i]=i;
	for (int i=1; i<n; ++i){
		cin>>a>>b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	dfs(1, -1);
	int root=find_centroid(1, -1);
	dfsmx(root, -1);
	dfsmn(1, -1);
	if (mnres[1]==1)swap(mnres[1], mnres[graph[1][0]]), mnans+=2;
	cout<<mnans<<" "<<mxans<<"\n";
	for (int i=1; i<=n; ++i)cout<<mnres[i]<<" ";
	cout<<"\n";
	for (int i=1; i<=n; ++i)cout<<rev[(in[i]+n/2)%n]<<" ";
}