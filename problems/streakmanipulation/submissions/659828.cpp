// Programmer: Shadow1

#include <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
using namespace std;

using ll = long long;
using ld = long double;
using ull = unsigned long long;
using str = string; // yay python!

#define i64 int64_t
#define show(x) cerr << (#x) << " = " << (x) << '\n';
#define output_vector(v) for(auto &x : v){cout << x << ' ';}cout << '\n';
#define output_pairvector(v) for(auto &x : v){cout << x.first << " " << x.second << '\n';}
#define read_vector(v) for(auto &x : v){cin >> x;}
#define vt vector
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define fir first
#define sec second
#define sz(x) ll(x.size())
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define int long long
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
// 
// 

const int maxn = 2e5 + 5;
const int INF = 1e9;

int n, m, k;
vector<int> a(maxn), p(maxn);


int run_dp(int c) {
    int dp[n+1][k+1];
    for(int i=0; i<=n; ++i) {
        for(int j=0; j<=k; ++j)
            dp[i][j] = INF;
    }
    for(int i=0; i<=n; ++i)
        dp[i][0] = 0;
    for(int j=1; j<=k; ++j) {
        int opt = 0;
        for(int i=1; i<=n; ++i) {
            if(i-c > opt && a[i-c] == 0 && dp[i-c-1][j-1] -(i-c) + p[i-c] < dp[max(0ll, opt-1)][j-1] - opt + p[opt]) {
                opt = i-c;
            }
            if(i < c)
                dp[i][j] = dp[i-1][j];
            else
                dp[i][j] = min(dp[i-1][j], dp[max(0ll, opt-1)][j-1] + i-opt - (p[i] - p[opt]));
        }
    }
    return dp[n][k];
}

void solve() {
    cin >> n >> m >> k;
    str s; cin >> s;
    for(int i=1; i<=n; ++i) 
        a[i] = s[i-1]-'0';
    for(int i=1; i<=n; ++i) {
        p[i] = p[i-1] + (a[i] == 1);
    }

    int low = 1, high = n;
    int ans = -1;
    while(low <= high) {
        int mid = (low + high) >> 1;
        // show(mid)
        if(run_dp(mid) <= m) {
            ans = mid;
            low = mid+1;
        }
        else
            high = mid-1;
    }
    cout << ans << '\n';
}






// CHECK YOUR OVERFLOWS!!!! 
signed main() {
    // freopen("output.txt", "w", stdout);
    // freopen("input.txt", "r", stdin);
    ios::sync_with_stdio(false);
    cin.tie(NULL); 
    int T = 1;
    cin >> T;
    for(int tc = 1; tc <= T; ++tc) {
        // cout << "Case #" << tc << ": ";
        solve();
    }

    return 0;
}