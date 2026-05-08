#include <bits/stdc++.h>
#define TWO_THIRDS 665496236
#define MOD 998244353
using namespace std;
int mul(int x, int y) {return (1LL*x*y)%MOD;}
int exp(int x, int y) {
	if(!y) return 1;
	return mul(exp(mul(x,x),y>>1),(y&1?x:1));
}
int seg[691210];
void up(int l, int r, int v) {
	for(l+=301210,r+=301210;l<r;l>>=1,r>>=1) {
		if(l&1) {seg[l]=max(seg[l],v);l++;}
		if(r&1) {r--;seg[r]=max(seg[r],v);}
	}
}
int qry(int x) {
	int ans = 0;
	for(x+=301210;x;x>>=1) ans=max(ans,seg[x]);
	return ans;
}
signed main() {
	int n; cin >> n;
	for(int i=0,l,r;i<n;i++) {
		cin >> l >> r;
		up(l,r+1,i+1);
	}
	int ans = 0;
	for(int i=0;i<301210;i++) {
		int last = qry(i);
		if(!last) continue;
		last=max(last,2);
		ans += exp(TWO_THIRDS,n-last+1);
		if(ans >= MOD) ans -= MOD;
	}
	cout << mul(ans, exp(3,n-1));
}