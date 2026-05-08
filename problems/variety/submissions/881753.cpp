#include <bits/stdc++.h>
using namespace std;

#define int long long

struct node {
	//range min segtree with pt update
	int s,e;
	int m;
	node *l, *r;
	int val;
	node (int _s, int _e) {
		s = _s; e = _e; m = (s+e)/2;
		if (s!=e) l = new node(s,m), r = new node(m+1,e);
		val = 2e18;
	}
	void upd(int n, int v) {
		if (s==e) {val = min(val,v); return;}
		if (n<=m) l->upd(n,v);
		else r->upd(n,v);
		val = min(l->val, r->val);
	}
	int qry(int x, int y) {
		if (x<=s and y>=e) return val;
		if (y<=m) return l->qry(x,y);
		else if (x>=m+1) return r->qry(x,y);
		else return min(l->qry(x,m), r->qry(m+1,y));
	}
}*root;

signed main() {
	int n,m,w; cin >> n >> m >> w;
	pair<pair<int,int>,int> a[m];
	for (int i = 0; i < m; i++) cin >> a[i].first.second >> a[i].first.first >> a[i].second;
	for (int i = 0; i < m; i++) a[i].second += w*(a[i].first.first-a[i].first.second+1);
	sort(a,a+m);
	root = new node(0,n-1);
	int dp[n]; for (int i = 0; i < n; i++) dp[i] = 2e18;
	//cost to cover from 0 to i
	for (int i = 0; i < m; i++) {
		if (a[i].first.second == 0) dp[a[i].first.first] = min(dp[a[i].first.first], a[i].second);
		else dp[a[i].first.first] = min(dp[a[i].first.first], a[i].second+root->qry(a[i].first.second-1, a[i].first.first-1));
		root->upd(a[i].first.first, dp[a[i].first.first]);
	}
	if (dp[n-1] == 2e18) cout << -1;
	else cout << dp[n-1]-w*n;
}