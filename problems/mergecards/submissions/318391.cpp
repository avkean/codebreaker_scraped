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

float dp[1005][1005], P[1005][1005], S[1005][1005];
int n, A[1005], B[1005];

void solve(){
	cin >> n;
	for(int i=1;i<=n;i++)cin >> A[i], B[i] = B[i-1] + A[i];
	for(int i=2;i<=n;i++){
		for(int j=1;j<=n-i+1;j++){
			dp[j][j+i-1] = (P[j][j+i-2] + S[j+1][j+i-1]) / (i - 1) + B[j+i-1] - B[j-1];
			P[j][j+i-1] = P[j][j+i-2] + dp[j][j+i-1];
			S[j][j+i-1] = S[j+1][j+i-1] + dp[j][j+i-1];
		}
	}
	cout << fixed << setprecision(10) << dp[1][n] << '\n';
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		//cout << "Case #" << tc1 << ": ";
		solve();
	}
}
