#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 2e5;
int par[MAXN][2];
int sz[MAXN][2];


int getp(int n, int t) {
	if (par[n][t] == n) return n;
	else return par[n][t] = getp(par[n][t], t);
}

void join(int x, int y, int t) {
	x = getp(x,t);
	y = getp(y,t);
	if (x==y) return;
	par[x][t] = y;
	sz[y][t] += sz[x][t];
}

signed main() {
	int n; cin >> n;
	for (int i = 0; i < n; i++) {
		par[i][0] = i; par[i][1] = i;
		sz[i][0] = 1; sz[i][1] = 1;
	}
	for (int i = 0; i < n-1; i++) {
		int s,e,t; cin >> s >> e >> t;
		s--;e--;
		join(s,e,t);
	}
	int ans = 0;
	for (int i = 0; i < n; i++) {
		if (getp(i,0)==i) ans += sz[i][0]*(sz[i][0]-1);
		if (getp(i,1)==i) ans += sz[i][1]*(sz[i][1]-1);
		int sz1 = sz[getp(i,0)][0]-1;
		int sz2 = sz[getp(i,1)][1]-1;
		ans += sz1*sz2;
	}
	cout << ans;
}