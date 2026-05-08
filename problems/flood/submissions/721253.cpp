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
#include <chrono>
#include <fstream>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

const int MOD = 1000000007;

vector<int> dsu, p, val;

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

void merge(int a, int b, int h){
	a=fp(a), b=fp(b);
	if (a==b)return;
	dsu[a]=b;
	val[b]=((val[b]+h-p[b])*(val[a]+h-p[a]))%MOD;
	p[b]=h;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m, h, a;
	cin>>n>>m>>h;
	dsu.resize(n*m, -1);
	p.resize(n*m, -1);
	val.resize(n*m, 0);
	vector<pair<int, pii> > edges;
	for (int i=0; i<n; ++i)for (int j=1; j<m; ++j)cin>>a, edges.pb(mp(a, mp(i*m+j, i*m+j-1)));
	for (int i=1; i<n; ++i)for (int j=0; j<m; ++j)cin>>a, edges.pb(mp(a, mp(i*m+j, i*m+j-m)));
	sort(edges.begin(), edges.end());
	for (auto c:edges)merge(c.se.fi, c.se.se, c.fi);
	cout<<(val[fp(0)]+h-p[fp(0)])%MOD;
}