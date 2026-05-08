#include "weightedguess.h"
#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace __gnu_pbds;
using namespace std;

// #pragma GCC optimize("Ofast")
// #pragma GCC optimize ("unroll-loops")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

#define ff first
#define sc second
#define pb push_back
#define ll long long
#define pll pair<ll, ll>
#define pii pair<int, int>
#define ull unsigned long long
#define all(x) (x).begin(),(x).end()

// #define int long long
// #define int unsigned long long

// #define ordered_set(T) tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>
// #define ordered_multiset(T) tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>

void open_file(string filename) {
    freopen((filename + ".in").c_str(), "r", stdin);
    freopen((filename + ".out").c_str(), "w", stdout);
}

// const ll mod = 1e9 + 7;
// const ll mod = 998244353;

const ll inf = 1e9;
const ll biginf = 1e18;
// const int maxN;

int n, dp[505][505], ask[505][505];
void init(int _n, vector<int> c) {
    n = _n;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) dp[i][j] = inf;
    for (int i = 0; i < n; i++) dp[i][i] = 0;
    for (int sz = 2; sz <= n; sz++) {
        for (int i = 0; i + sz - 1 < n; i++) {
            int j = i + sz - 1;
            for (int k = i; k <= j; k++) {
                if (dp[i][j] > c[k] + max(dp[i][k - 1], dp[k + 1][j])) {
                    dp[i][j] = c[k] + max(dp[i][k - 1], dp[k + 1][j]); ask[i][j] = k;
                }
            }
        }
    }
}
int rec(int l, int r) {
    if (l == r) return l;
    int cur = query(ask[l][r]);
    if (cur == 0) return ask[l][r];
    if (cur == -1) return rec(l, ask[l][r] - 1);
    return rec(ask[l][r] + 1, r);
}
int guess() {
    return rec(0, n - 1);
}