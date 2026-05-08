#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i))
int main(){
   ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, k; cin >> n >> k;
    vector<ll> v(n);
    REP(i, 0, n-1) cin >> v[i];
    ll l = 0, r = 2 * (ll)1e9 + 1;
    ll ans = LLONG_MAX;
    while (l <= r){
	ll mid = (l+r)/2;
	vector<ll> dp(n);
	dp[0] = 1;
	REP(i, 1, n-1){
		ll maxkeep = 1;
		REP(j, 0, i-1){
			if (abs(v[i] - v[j]) <=  mid*(i-j)){
				maxkeep = max(maxkeep, dp[j]+1);
			}
		}
		dp[i] = maxkeep;
	}
	
	ll needmodify = n - *max_element(dp.begin(), dp.end());

	if (needmodify <= k) {
		ans = mid;
		r = mid - 1;
	}
	else if (needmodify > k){
		l = mid + 1;
    	}
    }
    cout << ans;
}