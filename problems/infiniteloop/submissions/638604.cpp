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

int n, k, p=-1, ans=0;
vector<int> dist;
vector<vector<pii> > graph;

void dfs(int node, int d){
	dist[node]=d;
	for (auto num:graph[node]){
		if (num.fi==k%n)p=d+num.se;
		else if (dist[num.fi]==LLONG_MAX/2)dfs(num.fi, d+num.se);
	}
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>k;
	vector<int> vect(n);
	dist.resize(n, LLONG_MAX/2);
	graph.resize(n);
	for (int i=0; i<n; ++i)cin>>vect[i], graph[(i+vect[i])%n].pb(mp(i, vect[i]));
	dfs(k%n, 0);
	for (int i=0; i<n; ++i)if (dist[i]<=k)ans+=(p==-1?1:(k-dist[i])/p+1);
	cout<<ans;
}