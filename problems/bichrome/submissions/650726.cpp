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

const int MOD = 1000000007;

vector<int> dsu;

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

bool merge(int a, int b){
	a=fp(a), b=fp(b);
	if (a==b)return 0;
	dsu[a]=b;
	return 1;
}

int expo(int a, int b){
	int res=1;
	for (;b;b>>=1, a=(a*a)%MOD)if (b&1)res=(res*a)%MOD;
	return res;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m, k, mn=LLONG_MAX/2, a=0, b=0;
	cin>>n>>m>>k;
	vector<pair<int, pii> > vect(m);
	for (int i=0; i<m; ++i)cin>>vect[i].se.fi>>vect[i].se.se>>vect[i].fi;
	sort(vect.begin(), vect.end());
	for (int i=0; i<m; ++i){
		dsu.assign(n+1, -1);
		int c=vect[i].fi;
		merge(vect[i].se.fi, vect[i].se.se);
		for (auto t:vect)if (merge(t.se.fi, t.se.se))c+=t.fi;
		mn=min(mn, c);
		if (c==k)++a;
		else if (c>k)++b;
	}
	if (mn>k)cout<<0;
	else if (mn==k)cout<<(((expo(2, a)-2+MOD)%MOD)*(expo(2, b)%MOD))%MOD;
	else cout<<(((expo(2, a+1)-2+MOD)%MOD)*(expo(2, b)%MOD))%MOD;
}