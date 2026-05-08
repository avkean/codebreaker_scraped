#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define pf push_front
#define mp make_pair
#define fi first
#define se second
#define int long long
#define all(x) (x).begin(), (x).end()

typedef long double ld;
typedef long long ll;
typedef pair<ll,ll> pll;
typedef pair<int,int> pii;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<vector<int>> vvi;
typedef vector<vector<bool>> vvb;
typedef vector<vector<ll>> vvll;
typedef vector<string> vs;
typedef vector<vector<string>> vvs;
typedef vector<char> vc;
typedef vector<vector<char>> vvc;
typedef map<int, int> mii;
typedef unordered_map<int, int> umii;

const int mod = 1e9 + 7;
const int inf = INTMAX_MAX;
const bool tc = false;

int n;
int dp[1000001]; map<int, vector<pii>> e; // e[end] = {start, coins}

inline void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        int l, r, c;
        cin >> l >> r >> c;
        e[r].pb({l, c});
        //cout << r << " " << l << " " << c << '\n';
    }

    for (int i = 1; i <= 1e6; i++) {
        dp[i] = dp[i - 1];
        for (auto &x : e[i]) {
            dp[i] = max(dp[i], x.se + dp[x.fi - 1]);
        }
    }

    cout << dp[1000000] << '\n';
}

void setIO(string s) {
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

signed main() {
    ios::sync_with_stdio(false);
    cout.tie(0);
    cin.tie(0);
    //setIO();

    int t = 1;
    if (tc) {
        cin >> t;
    }

    while (t--) {
        solve();
    }
}