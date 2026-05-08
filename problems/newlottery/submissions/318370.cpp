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

int memo[35][2][2][2], a, b, k;

int dp(int x = 30, bool b1 = 1, bool b2 = 1, bool b3 = 1){
	if(x == -1)return 1;
	if(memo[x][b1][b2][b3] != -1)return memo[x][b1][b2][b3];
	bool can = (!b1 || a >> x & 1);
	bool can2 = (!b2 || b >> x & 1);
	int ans = 0;
	if(b3){
		if(k >> x & 1){
			if(can && can2)ans += dp(x - 1, b1, b2, b3);
			if(can2)ans += dp(x - 1, !can, b2, 0);
			if(can)ans += dp(x - 1, b1, !can2, 0);
			ans += dp(x - 1, !can, !can2, 0);
		}
		else{
			if(can2)ans += dp(x - 1, !can, b2, 1);
			if(can)ans += dp(x - 1, b1, !can2, 1);
			ans += dp(x - 1, !can, !can2, 1);
		}
	}
	else{
		if(can && can2)ans += dp(x - 1, b1, b2, b3);
		if(can2)ans += dp(x - 1, !can, b2, 0);
		if(can)ans += dp(x - 1, b1, !can2, 0);
		ans += dp(x - 1, !can, !can2, 0);
	}
	return memo[x][b1][b2][b3] = ans;
}

void solve(){
	cin >> a >> b >> k;
	a--; b--; k--;
	memset(memo, -1, sizeof(memo));
	cout << dp() << '\n';
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		cout << "Case #" << tc1 << ": ";
		solve();
	}
}
