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
vector<vector<int> > graph, twok;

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

int findcentroid(int node, int p, int size){
	for (auto num:graph[node])if (num!=p&&lvl[num]==-1&&sz[num]>size/2)return findcentroid(num, node, size);
	return node;
}

void build(int node, int p, int d){
	int c=findcentroid(node, p, dfs_size(node, p));
	par[c]=p;
	lvl[c]=d;
	for (auto num:graph[c])if (num!=p&&lvl[num]==-1)build(num, c, d+1);
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m, a, b;
	cin>>n>>m;
	graph.resize(n);
	lvl.resize(n, -1);
	par.resize(n);
	depth.resize(n);
	sz.resize(n);
	twok.resize(n, vector<int>(20));
	vector<priority_queue<pii, vector<pii>, greater<pii> > > node(n);
	vector<priority_queue<pii> > people(n);
	for (int i=1; i<n; ++i){
		cin>>a>>b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	dfs(0, 0, 0);
	build(0, -1, 0);
	for (int i=0; i<n; ++i){
		int c=i;
		while (c!=-1)node[c].push(mp(dist(c, i), i)), c=par[c];
	}
	vector<pii> vect(m);
	for (int i=0; i<m; ++i){
		cin>>a>>b;
		vect[i]=mp(a, b);
		int c=a;
		while (c!=-1)people[c].push(mp(b-dist(c, a), i)), c=par[c];
	}
	vector<int> ans(m, -1), cc(n);
	for (int i=0; i<n; ++i)cin>>cc[i];
	priority_queue<pair<int, pii>, vector<pair<int, pii> >, greater<pair<int, pii> > > pq;
	pq.push(mp(0, mp(0, 0)));
	vector<vector<bool> > visited(max(n, m), vector<bool>(2, 0));
	while (pq.size()){
		int d=pq.top().fi, cnode=pq.top().se.fi, t=pq.top().se.se;
		pq.pop();
		if (visited[cnode][t])continue;
		visited[cnode][t]=1;
		if (t){
			for (int c=cnode; c!=-1; c=par[c])while (people[c].size()&&people[c].top().fi>=dist(c, cnode)){
				pq.push(mp(d, mp(people[c].top().se, 0)));
				people[c].pop();
			}
		}
		else{
			ans[cnode]=d;
			for (int c=vect[cnode].fi; c!=-1; c=par[c])while (node[c].size()&&node[c].top().fi+dist(c, vect[cnode].fi)<=vect[cnode].se){
				pq.push(mp(d+cc[node[c].top().se], mp(node[c].top().se, 1)));
				node[c].pop();
			}
		}
	}
	for (auto a:ans)cout<<a<<" ";
}