#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define ull unsigned long long

int n, k;

vector<vector<ll>> dp;
const int MOD = 1e9 + 7;

ll solve(int n, int k) {
    if (k == 0) {
        return 1;
    }
    if (n == 0 || k < 0) {
        return 0;
    }

    if (dp[n][k] != -1) {
        return dp[n][k];
    }

    dp[n][k] = (solve(n - 1, k) + solve(n, k - n)) % MOD;
    return dp[n][k];
}

int main()
{
    ll n, k;
    cin >> n >> k;

    dp.resize(n + 1, vector<ll>(k + 1, -1));

    cout << solve(n, k);

    return 0;
}