#include <bits/stdc++.h>
using namespace std;

//#define int long long
typedef long long ll;
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#define prev pre
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif

int l, r, t, k;
ll n;
const int mod = 1e9 + 7;

vector<ll> memo(1000), prev(1000);
int X[1005];
ll res[1005];
void dp(ll x){
	if(x == 1){
		for(int i=0;i<k;i++)prev[i] = X[i];
		return;
	}
	ll half = x / 2;
	dp(half);
	for(int i=0;i<k;i++)res[i] = 0;
	for(int i=0;i<k;i++){
		for(int j=0;j<k;j++){
			res[(i + j)%k] += prev[i] * prev[j] % mod, res[(i + j)%k] %= mod;
		}
	}
	if(x&1){
		for(int i=0;i<k;i++)memo[i] = 0;
		for(int i=0;i<k;i++){
			for(int j=0;j<k;j++)memo[(i + j)%k] += res[i] * X[j] % mod, memo[(i + j)%k] %= mod;
		}
	}
	else for(int i=0;i<k;i++)memo[i] = res[i];
	prev = memo;
}

void solve(){
	cin >> l >> r >> n >> t >> k;
	
	for(int i=0;i<k;i++){
		ll tmp = l / k * k + i;
		if(tmp < l)tmp += k;
		ll tmp2 = r / k * k + i;
		if(tmp2 > r)tmp2 -= k;
		X[i] = (tmp2 >= tmp ? (tmp2 - tmp) / k + 1 : 0);
	}
	if(n == 1){
		cout << X[t] << '\n';
		return;
	}
	dp(n);
	cout << memo[t] << '\n';
	
	/*
	int ans = 0;
	for(int i=0;i<=min(k*k, n);i++){
		int tmp = dp[k][t][i];
		int rem = n - i;
		if(rem%k)continue;
		cout << tmp << " " << i << '\n';
		int buckets = rem / k;
		ans += tmp * expo(comb, buckets);
		ans %= mod;
	}
	cout << ans;
	*/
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
