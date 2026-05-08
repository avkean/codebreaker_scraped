#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

pi dp[2005][10005];
int n, x, y;
pi A[2005];

pi big(pi a, pi b){
	if(a.fi == b.fi)return (a.se < b.se ? a : b);
	return (a.fi < b.fi ? b : a);
}

void solve(){
	cin >> n >> x >> y;
	for(int i = 1; i <= n; i++){
		cin >> A[i].fi >> A[i].se;
	}
	sort(A + 1, A + n + 1);
	for(int i = 1; i <= n; i++){
		for(int j = 0; j <= y; j++){
			dp[i][j] = dp[i-1][j];
			if(dp[i][j].se + A[i].fi <= x){
				dp[i][j].se += A[i].fi;
				dp[i][j].fi++;
			}
			if(j >= A[i].se){
				pi tmp = dp[i-1][j - A[i].se];
				tmp.fi++;
				dp[i][j] = big(dp[i][j], tmp);
			}
			
		}
	}
	cout << dp[n][y].fi;
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	//cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		// cout << "Case #" << tc1 << ": ";
		solve();
	}
}
