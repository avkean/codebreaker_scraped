#include <bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
#define pb push_back
#define rep(i,s,n) for(int i=s;i<=n;i++)
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n,m;
    cin>>n>>m;
    int L = 2e5 + 5;
    vi p(L),t(L),c(L),r(L);
    rep(i,1,n) cin>>p[i];
    rep(i,1,n) cin>>c[i];
    rep(i,1,m) cin>>t[i];
    rep(i,1,m) cin>>r[i];
    vector<int> mx(L);
    int cur = 1;
    while(t[cur]<p[1]) cur++;
    rep(i,2,n) {
        while(cur<=m && t[cur] < p[i]) {
			mx[i] = max(mx[i], r[cur]);
			cur++;
		}
    }
    //rep(i,1,n) cout << mx[i] << ' ';
   	vi dp(L); 
	int ans = 0;
    vi id(L), pre(L);
    pre[1] = c[1];
    id[0] = -1; id[1] = -1;
    rep(i,2,n) {
		pre[i] = pre[i-1] + c[i];
		int j = i-1;
		int u = c[j];
		while(u<mx[i]) {
			if(j<0 || id[j] < 0) break;
			u+=pre[j-1] - pre[id[j]-1];
			j = id[j];
		}
		if(u>=mx[i]&&j>0) {
			id[i] = j;
			dp[i] = dp[id[i]]+1;
			ans+=dp[i];
		}
	}
	//rep(i,1,n) cout << dp[i] << ' ';
	cout << ans;
    return 0;
}
