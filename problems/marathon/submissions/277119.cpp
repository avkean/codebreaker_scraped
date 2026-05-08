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

int memo[10001][101][101], n, e, s, b, R[10005], T[10005];
vector <pi> adj[10005];

int dp(int x, int y, int z){
	if(x == n + 1)return 0;
	if(memo[x][y][z] != -1)return memo[x][y][z];
	int ans = 1e18;
	for(auto [i, j] : adj[x]){
		ans = min(ans, dp(i, max(1ll, y - 1), z) + j / y);
		if(z && i != n+1) ans = min(ans, dp(i, min(s, y + R[i]), z - 1) + j / y + T[i]);
	}
	return memo[x][y][z] = ans;
}

void solve(){
	cin >> n >> e >> s >> b;
	for(int i=1;i<=n;i++)cin >> R[i];
	for(int i=1;i<=n;i++)cin >> T[i];
	while(e--){
		int a, bb, c; cin >> a >> bb >> c;
		adj[a].push_back({bb, c});
	}
	memset(memo, -1, sizeof(memo));
	cout << dp(0, s, b) << '\n';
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
