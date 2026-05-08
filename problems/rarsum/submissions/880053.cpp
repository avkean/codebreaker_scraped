#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	int n,k,l; cin >> n >> k >> l;
	int ans = -2e18;
	int tmp[k]; for (int i = 0; i < k; i++) tmp[i] = 2e18;
	int psum[n+1]; psum[0] = 0;
    if (l==0) tmp[0] = 0;
	for (int i = 1; i <= n; i++) {
		int a; cin >> a;
		psum[i] = psum[i-1]+a;
        if (i-l>=0) {tmp[(i-l)%k] = min(tmp[(i-l)%k], psum[i-l]);}
        ans = max(ans, psum[i]-tmp[i%k]);
	}
	cout << ans;
}