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

#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

struct ooga{
	int l, r, lca, i;
	bool t;
};

const int BLK = 750;

int counter=-1, mx=0, L=0, R=-1, in[100005], out[100005], depth[100005], rev[200005], cc[100005], freq[100005], bb[200005], vect[100005], twok[100005][20], ans[100005][2];
vector<int> graph[100005];

void dfs(int node, int par, int d){
	in[node]=++counter;
	depth[node]=d;
	twok[node][0]=par;
	for (int i=1; i<20; ++i)twok[node][i]=twok[twok[node][i-1]][i-1];
	for (auto num:graph[node])if (num!=par)dfs(num, node, d+1);
	out[node]=++counter;
	rev[in[node]]=rev[out[node]]=node;
}

int lca(int a, int b){
	if (depth[a]<depth[b])swap(a, b);
	for (int i=0, k=depth[a]-depth[b]; i<20; ++i)if (k&(1<<i))a=twok[a][i];
	if (a==b)return a;
	for (int i=19; i>=0; --i)if (twok[a][i]!=twok[b][i])a=twok[a][i], b=twok[b][i];
	return twok[a][0];
}

bool custom(ooga a, ooga b){
	if (a.l/BLK==b.l/BLK)return a.r<b.r;
	return a.l/BLK<b.l/BLK;
}

void add(int a){
	--cc[freq[a]];
	++freq[a];
	++cc[freq[a]];
	if (freq[a]>mx)mx=freq[a];
}

void del(int a){
	--cc[freq[a]];
	--freq[a];
	++cc[freq[a]];
	if (!cc[mx])--mx;
}

void zor(int i){
	bb[rev[i]]=!bb[rev[i]];
	if (bb[rev[i]])add(vect[rev[i]]);
	else del(vect[rev[i]]);
}

void update(int l, int r){
	while (R<r)++R, zor(R);
	while (l<L)--L, zor(L);
	while (r<R)zor(R), --R;
	while (L<l)zor(L), ++L;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, a, b, q, k;
	cin>>n;
	for (int i=0; i<n; ++i)cin>>vect[i];
	for (int i=1; i<n; ++i){
		cin>>a>>b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	dfs(0, 0, 0);
	cin>>q>>k;
	vector<ooga> queries;
	for (int i=0; i<q; ++i){
		cin>>a>>b;
		if (in[a]>in[b])swap(a, b);
		if (out[a]>=out[b])queries.pb({in[a], in[b], -1, i, 0});
		else queries.pb({out[a], in[b], in[lca(a, b)], i, 0});
		if (k){
			a=(a+1)%n, b=(b+1)%n;
			if (in[a]>in[b])swap(a, b);
			if (out[a]>=out[b])queries.pb({in[a], in[b], -1, i, 1});
			else queries.pb({out[a], in[b], in[lca(a, b)], i, 1});
		}
	}
	sort(queries.begin(), queries.end(), custom);
	for (auto c:queries){
		update(c.l, c.r);
		if (c.lca!=-1)zor(c.lca);
		ans[c.i][c.t]=(cc[mx]==1);
		if (c.lca!=-1)zor(c.lca);
	}
	for (int i=0, res=0; i<q; ++i){
		res=ans[i][res*k];
		cout<<res<<"\n";
	}
}