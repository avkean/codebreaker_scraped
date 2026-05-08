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

int n;
string s, t;

void solve(){
	cin >> n >> s >> t;
	int cnt = 0;
	for(auto i : t)cnt += (i == '1');
	if((int)s.length() <= 8){
		int ans = 0;
		for(auto i : s)ans = ans * 10 + (i - '0');
		if(ans < cnt){
			cout << 0;
			return;
		}
		if(cnt >= 2){
			cout << 0;
			return;
		}
		ans -= cnt;
		if(ans%2 || (n%2 == 0 && ans != 0))cout << 0;
		else cout << 1;
		return;
	}
	if(cnt >= 2){
		cout << 0;
		return;
	}
	int x = s[(int)s.length() - 1] - '0';
	x %= 2;
	if(x != cnt%2 || n%2 == 0)cout << 0;
	else cout << 1;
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
