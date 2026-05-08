#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define ull unsigned long long

const int MOD = 1e9 + 7;

int main()
{
    ll n, k;
    cin >> n >> k;
    vector<ll> v(n);
    vector<ll> dp(n, LLONG_MAX);


    for (ll i = 0; i < n; ++i)
    {
        cin >> v[i];
    }

    dp[0] = v[0];

    for (ll i = 1; i < n; ++i)
    {
        if (i >= 2) dp[i] = min(dp[i - 1], dp[i - 2]);
        else dp[i] = 0;
        dp[i] += v[i];
    }

    ll ans = -1;

    for (ll i = 0; i < n; ++i)
        if (dp[i] <= k)
            ans = i;

    cout << ans + 1;

    return 0;
}