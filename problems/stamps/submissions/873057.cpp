#include <bits/stdc++.h>
#define owo ios_base::sync_with_stdio(0);cin.tie(0);
#define all(v) (v).begin(),(v).end()
#define rall(v) (v).rbegin(),(v).rend()
#define f0r(i,n) for(int i=0;i<n;i++)
#define pb push_back
#define fi first
#define se second
#define pii pair<int, int>
typedef long long int ll;
using namespace std;

pair<ll,ll> dp[105][10005] = { };
// dp[id taken][sum] = {# coins, # ways}

int main() {
    owo
    
    int p, s; cin >> p >> s;
    vector<ll> a(s+1); f0r(i,s) cin >> a[i+1];
    for (int i = 0; i <= s; i++) {
    	for (int j = 0; j <= p; j++) {
    		dp[i][j].fi = 1e18;
    	}
    }
    dp[0][0] = {0,1};
    for (int i = 1; i <= s; i++) {
    	for (int j = 0; j <= p; j++) {
    		dp[i][j] = dp[i-1][j];
    		if (j < a[i]) continue;
    		if (dp[i][j].fi > dp[i][j-a[i]].fi+1) {
    			dp[i][j].fi = dp[i][j-a[i]].fi+1;
    			dp[i][j].se = dp[i][j-a[i]].se;
    		} else if (dp[i][j].fi == dp[i][j-a[i]].fi+1) {
    			dp[i][j].se += dp[i][j-a[i]].se;
    		}
    	}
    }
    if (dp[s][p].fi == 1e18) cout << -1;
    else cout << dp[s][p].fi << "\n" << dp[s][p].se;
    
    return 0;
}