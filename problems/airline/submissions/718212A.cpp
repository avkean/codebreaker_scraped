#include "alice.h"
#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

void Alice(int n, int m, int a[], int b[]){
	if (n==1||n==2){
		InitG(n, m);
		if (m)MakeG(0, 0, 1);
		return;
	}
	vector<pii> res;
	for (int i=0; i<m; ++i)res.pb(mp(a[i], b[i]));
	for (int i=0; i<n; ++i)for (int j=0; j<10; ++j)if (i&(1<<j))res.pb(mp(i, n+j));
	for (int i=0; i<10; ++i)res.pb(mp(n+i, n+10));
	for (int i=0; i<n+10; ++i)res.pb(mp(i, n+11));
	for (int i=0; i<9; ++i)res.pb(mp(n+i, n+i+1));
	InitG(n+12, res.size());
	for (int i=0; i<res.size(); ++i)MakeG(i, res[i].fi, res[i].se);
}