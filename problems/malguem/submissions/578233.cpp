#include <bits/stdc++.h>
#include "malguem.h"
using namespace std;

#define LLONG_MAX INT_MAX
#define LLONG_MIN INT_MIN
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int counter=0, n;
vector<int> depth, in, out, aa, bb;
vector<vector<int> > graph, twok;

void dfs(int node, int par, int d){
	in[node]=++counter;
	depth[node]=d;
	twok[node][0]=par;
	for (int i=1; i<20; ++i)twok[node][i]=twok[twok[node][i-1]][i-1];
	for (auto num:graph[node])if (num!=par)dfs(num, node, d+1);
	out[node]=++counter;
}

int kth(int a, int k){
	for (int i=0; i<20; ++i)if (k&(1<<i))a=twok[a][i];
	return a;
}

pii lca(int a, int b){
	if (depth[a]>depth[b])a=kth(a, depth[a]-depth[b]);
	else b=kth(b, depth[b]-depth[a]);
	if (a==b)return mp(a, -1);
	for (int i=19; i>=0; --i)if (twok[a][i]!=twok[b][i])a=twok[a][i], b=twok[b][i];
	return mp(twok[a][0], b);
}

bool custom(int a, int b){
	return in[a]<in[b];
}

bool custom2(int a, int b){
	return out[a]<out[b];
}
 
void start_game(int N, int M, vector<int> r, vector<int> s){
	n=N;
	counter=0;
	graph.clear();
	twok.clear();
	depth.clear();
	in.clear();
	out.clear();
	aa.clear();
	bb.clear();
	graph.resize(n+1);
	twok.resize(n+1, vector<int>(20));
	depth.resize(n+1);
	in.resize(n+1);
	out.resize(n+1);
	aa.resize(n);
	bb.resize(n);
	for (int i=0; i<n-1; ++i){
		graph[r[i]].pb(s[i]);
		graph[s[i]].pb(r[i]);
	}
	dfs(1, 1, 0);
	for (int i=0; i<n; ++i)aa[i]=bb[i]=i+1;
	sort(aa.begin(), aa.end(), custom);
	sort(bb.begin(), bb.end(), custom2);
	send_A(aa);
	send_B(bb);
}

int querya(int l, int r){
	int low=LLONG_MAX/2, high=LLONG_MIN/2;
	for (int i=0; i<n; ++i)if (l<in[aa[i]]&&in[aa[i]]<r)low=min(low, i), high=max(high, i);
	if (low<=high)return query_min(1, low+1, high+1);
	return LLONG_MAX/2;
}

int queryb(int l, int r){
	int low=LLONG_MAX/2, high=LLONG_MIN/2;
	for (int i=0; i<n; ++i)if (l<out[bb[i]]&&out[bb[i]]<r)low=min(low, i), high=max(high, i);
	if (low<=high)return query_min(2, low+1, high+1);
	return LLONG_MAX/2;
}

int find_mex(int a, int b){
	int ans=n;
	if (in[a]>in[b])swap(a, b);
	pii res=lca(a, b);
	if (res.se==-1){
		ans=min(ans, queryb(-1, in[b]));
		ans=min(ans, querya(in[b], out[a]));
		ans=min(ans, queryb(out[a], LLONG_MAX/2));
	}
	else{
		ans=min(ans, queryb(-1, in[a]));
		ans=min(ans, querya(in[a], in[res.se]));
		ans=min(ans, queryb(in[res.se], in[b]));
		ans=min(ans, querya(in[b], LLONG_MAX/2));
		ans=min(ans, queryb(out[res.fi], LLONG_MAX/2));
	}
	return ans;
}