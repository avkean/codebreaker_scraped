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
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

vector<pii> dsu;

pii fp(int node){
	if (dsu[node].fi==node)return dsu[node];
	pii par=fp(dsu[node].fi);
	return dsu[node]=mp(par.fi, par.se^dsu[node].se);
}

bool merge(int a, int b){
	pii pa=fp(a), pb=fp(b);
	if (pa.fi==pb.fi)return 1^dsu[a].se^dsu[b].se;
	dsu[pa.fi]=mp(pb.fi, 1^pa.se^pb.se);
	return 0;
}

int32_t main(){
	int n, q, a, b, i;
	cin>>n>>q;
	dsu.resize(n+1);
	for (i=1; i<=n; ++i)dsu[i]=mp(i, 0);
	for(i=1; i<=q; ++i){
		cin>>a>>b;
		if (merge(a, b))break;
	}
	cout<<i;
}