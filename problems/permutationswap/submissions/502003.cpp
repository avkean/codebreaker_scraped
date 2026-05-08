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

vector<int> dsu, sz;

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

void merge(int a, int b){
	a=fp(a), b=fp(b);
	if (a==b)return;
	if (sz[a]>sz[b])swap(a, b);
	dsu[a]=b;
	sz[b]+=sz[a];
}

int32_t main(){
	int n, a;
	cin>>n;
	sz.resize(n+1, 1);
	dsu.resize(n+1, -1);
	bitset<1000005> ans;
	vector<int> vect(n), c(n+1, 0);
	for (int i=0; i<n; ++i)cin>>vect[i];
	for (int i=0; i<n; ++i)cin>>a, merge(a, vect[i]);
	for (int i=1; i<=n; ++i)if (dsu[i]==-1)++c[sz[i]];
	ans[0]=1;
	for (int i=1; i<=n; ++i){
		while (c[i])for (int j=0; (1<<j)*i<=min(n, c[i]*i); ++j)ans|=(ans<<((1<<j)*i)), c[i]-=(1<<j);
		cout<<ans[i];
	}
}
