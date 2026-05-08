#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin>>n>>m;
    vi a(n+1), b(m+1);
    rep(i,1,n) cin>>a[i];
    rep(i,1,m) cin>>b[i];
    int x = b[1];
    rep(i,2,m) x = __gcd(x, b[i]);
    vector<vi> dp(n+1, vi(2, 0));
    rep(i,1,x) {
		dp[i][0]=a[i];
		dp[i][1]=-a[i];
	}
    rep(i,x+1,n) {
		dp[i][0] = max(dp[i-x][0]+a[i], 
					   dp[i-x][1]-a[i]);
		dp[i][1]=max(dp[i-x][1]+a[i],
					 dp[i-x][0]-a[i]);
	}
	int res = LLONG_MIN;
	rep(j,0,1) {
		int ans = 0;
		rep(i,n-x+1,n) ans+=dp[i][j];
		res=max(res,ans);
	}
	cout << res;
    return 0;
}



