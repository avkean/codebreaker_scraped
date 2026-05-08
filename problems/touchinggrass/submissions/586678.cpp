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

vector<int> depth, lvl, par, sz;
vector<vector<int> > graph, twok, ft[2];

void dfs(int node, int p, int d){
	depth[node]=d;
	twok[node][0]=p;
	for (int i=1; i<20; ++i)twok[node][i]=twok[twok[node][i-1]][i-1];
	for (auto num:graph[node])if (num!=p)dfs(num, node, d+1);
}

int kth(int a, int k){
	for (int i=0; i<20; ++i)if (k&(1<<i))a=twok[a][i];
	return a;
}

int lca(int a, int b){
	if (depth[a]<depth[b])swap(a, b);
	a=kth(a, depth[a]-depth[b]);
	if (a==b)return a;
	for (int i=19; i>=0; --i)if (twok[a][i]!=twok[b][i])a=twok[a][i], b=twok[b][i];
	return twok[a][0];
}

int dist(int a, int b){
	return depth[a]+depth[b]-2*depth[lca(a, b)];
}

int dfs_size(int node, int p){
	sz[node]=1;
	for (auto num:graph[node])if (num!=p&&lvl[num]==-1)sz[node]+=dfs_size(num, node);
	return sz[node];
}

int centroidfind(int node, int p, int size){
	for (auto num:graph[node])if (num!=p&&lvl[num]==-1&&sz[num]>size/2)return centroidfind(num, node, size);
	return node;
}

void build(int node, int p, int d){
	int size=dfs_size(node, p), c=centroidfind(node, p, size);
	lvl[c]=d;
	par[c]=p;
	sz[c]=size;
	ft[0][c].resize(sz[c]+2, 0);
	ft[1][c].resize(sz[c]+2, 0);
	for (auto num:graph[c])if (lvl[num]==-1)build(num, c, d+1);
}

void update(int t, int i, int v, bool c){
	for (;i<=sz[t]+1; i+=i&-i)ft[c][t][i]+=v;
}

int query(int t, int i, bool c){
	int res=0;
	for (;i;i-=i&-i)res+=ft[c][t][i];
	return res;
}

void cupdate(int node, int v){
	for (int c=node; c!=-1; c=par[c]){
		update(c, dist(c, node)+1, v, 0);
		if (par[c]!=-1)update(c, dist(node, par[c])+1, v, 1);
	}
}

int cquery(int node, int k){
	int res=0;
	for (int c=node; c!=-1; c=par[c]){
		if (k>=dist(c, node))res+=query(c, min(k-dist(c, node), sz[c])+1, 0);
		if (par[c]!=-1&&k>=dist(node, par[c]))res-=query(c, min(k-dist(node, par[c]), sz[c])+1, 1);
	}
	return res;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, q, a, b, prev=0;
	cin>>n>>q;
	graph.resize(n+1);
	lvl.resize(n+1, -1);
	sz.resize(n+1);
	ft[0].resize(n+1);
	ft[1].resize(n+1);
	par.resize(n+1);
	depth.resize(n+1);
	twok.resize(n+1, vector<int>(20));
	vector<int> vect(n+1);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	for (int i=1; i<n; ++i){
		cin>>a>>b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	dfs(1, 1, 0);
	build(1, -1, 0);
	for (int i=1; i<=n; ++i)cupdate(i, vect[i]);
	while (q--){
		cin>>a;
		if (a)cin>>a>>b, a^=prev, b^=prev, cupdate(a, b-vect[a]), vect[a]=b;
		else cin>>a>>b, a^=prev, b^=prev, prev=cquery(a, b), cout<<prev<<"\n";
	}
}