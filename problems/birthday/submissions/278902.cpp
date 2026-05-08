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

int fac[100005], val[100005];
const int mod = 1e9 + 7;
int n, m, q;
int expo(int a, int b){
	int res = 1;
	while(b){
		if(b & 1)res *= a, res %= mod;
		a *= a, a %= mod;
		b >>= 1;
	}
	return res;
}

int nck(int nn, int k){
	if(nn < k)return 0;
	return fac[nn] * expo(fac[nn-k], mod - 2) % mod * expo(fac[k], mod - 2) % mod;
}

void solve(){
	cin >> n >> m >> q;
	val[1] = 2;
	fac[0] = 1;
	for(int i = 1; i <= (int)1e5; i++)fac[i] = fac[i-1] * i, fac[i] %= mod;
	for(int i = 2; i <= (int)1e5; i++){
		val[i] = 2 * val[i-1] - nck(i - 1, n);
		val[i] = (val[i] + mod) % mod;
	}
	while(q--){
		int t, x; cin >> t >> x;
		if(t == 1)cout << val[x] << '\n';
		else cout << nck(m + 1, x + 1) << '\n';
	}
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
