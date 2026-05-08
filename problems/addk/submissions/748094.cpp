#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep0(i, n) for(int i = 0; i<n;i++)
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define pq priority_queue<int>
const int N = 100005;
int n,k,Q,tp;
int a[N]; //fenwick

void upd(vi &ft, int p, int v) {
	for(; p<=n; p += p & -p) ft[p] += v;
}

int qry(vi &ft, int i) {
	int res = 0;
	for(;i;i -= i&-i) res += ft[i];
	return res;
}

int range(vi &ft, int l, int r) {
	return (l>r ? 0 : qry(ft, r) - qry(ft, l-1));
} 

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> n >> k;
    vi ft1(N+5), ft2(N+5);
	rep(i,1,n) {
		cin >> a[i];
		upd(ft1,i,a[i]);
		upd(ft2,i,a[i]*i);
	}
    cin >> Q;
    while(Q--){
		cin >> tp;
		//rep(i,0,14) cout << ft1[i] << ' ';
		//cout << "yaya\n";
		if(tp==1) {
			int q[k], dif1[k], dif2[k];
			rep(i,0,k-1) cin >> q[i];
			int o = a[q[0]];
			rep(i,1,k-1) {
				dif1[i-1] = a[q[i]] - a[q[i-1]];
				dif2[i-1] = a[q[i]]*q[i-1] - a[q[i-1]]*q[i-1];
				a[q[i-1]] = a[q[i]];
			}
			dif1[k-1] = o - a[q[k-1]];
			dif2[k-1] = o*q[k-1] - a[q[k-1]]*q[k-1];
			a[q[k-1]] = o;
			rep(i,0,k-1) {
			  upd(ft1, q[i], dif1[i]);
			  upd(ft2, q[i], dif2[i]);
			}
		} else {
			int l,r,m,ans = 0;
			cin >> l >> r >> m;
			int x = min(l+m-1, r-m+1);
			bool f = (l+m-1<=r-m+1 ? 1 : 0);
			ans += range(ft1, l, x-1)*(1-l) + range(ft2, l, x-1);
			ans += range(ft1, r+l-x+1, r)*(r+1) - range(ft2, r+l-x+1, r);
			ans += range(ft1, x, r+l-x) * (f ? m : r-l-m+2);
			cout << ans << "\n";
		}
		
	}
    return 0;
}

