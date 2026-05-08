#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	ios_base::sync_with_stdio(false);

cin.tie(NULL);

	int n,k; cin >> n >> k;
	int a[n]; for (int i = 0; i < n; i++) cin >> a[i];
	pair<int,int> dq[n+1];
	int l = 0;
	int r = 0;
	dq[r]={0,-1};
	r++;
	int ans = 0;
	int p = 0;
	for (int i = 0; i < n; i++) {
		p += a[i];
		while (l < r && dq[l].second < i-k) l++;
		if (l<r) ans = max(ans, p-dq[l].first);
		while (l<r && dq[r-1].first > p) r--;
		dq[r]={p,i};
		r++;
	}
	cout << ans;
}