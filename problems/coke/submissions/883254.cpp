#include <iostream>
#include <vector>
#include <algorithm>
#define fi first
#define se second
#define MAXN 3001

typedef long long ll;

using namespace std;

signed main() {
	// your code goes here
    ios_base::sync_with_stdio(false); cin.tie(0);
    int n, k, c[MAXN], s[MAXN], caf[MAXN] = {0};
    ll dp[MAXN] = {0};
    vector<pair<int, int>> cokes;
    cin >> n >> k;
    for (int i=0; i<n; i++) cin >> c[i]; 
    for (int i=0; i<n; i++) cin >> s[i];
    for (int i=0; i<n; i++) cokes.push_back({c[i], s[i]});
    sort(cokes.begin(), cokes.end(), [] (const auto& l, const auto& r) {return r.fi * l.se < l.fi * r.se;});
    
    // for (int i=0; i<n; i++) cout << "{" << cokes[i].first << ", " << cokes[i].second << "} "; cout << '\n';

    fill(dp, dp + k + 1, -1e18);
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        for (int j = k; j >= cokes[i].fi; j--) {
            dp[j] = max(dp[j], dp[j - cokes[i].fi] + 1LL * (j - cokes[i].fi) * cokes[i].se);
        }
    }
    ll ans = 0;
    for (int j = 0; j <= k; j++) ans = max(ans, dp[j]);
    cout << ans;
}