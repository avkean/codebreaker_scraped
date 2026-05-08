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
#include <random>
#include <fstream>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

vector<int> dsu;

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

void merge(int a, int b){
	a=fp(a), b=fp(b);
	if (a==b)return;
	dsu[a]=b;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m, a, b;
	cin>>n>>m;
	dsu.resize(n+1, -1);
	vector<int> vect(n+1), dp(n+1, 0);
	vector<vector<pii> > graph(200005);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	while (m--){
		cin>>a>>b;
		if (vect[a]<vect[b])graph[vect[a]].pb(mp(a, b));
		else if (vect[a]>vect[b])graph[vect[b]].pb(mp(b, a));
		else merge(a, b);
	}
	dp[fp(1)]=1;
	for (int i=1; i<=200005; ++i)for (auto c:graph[i]){
		a=fp(c.fi), b=fp(c.se);
		if (dp[a])dp[b]=max(dp[b], dp[a]+1);
	}
	cout<<dp[fp(n)];
}

