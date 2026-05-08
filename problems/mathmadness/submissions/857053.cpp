#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, k;
    cin >> n >> k;

    vector<pair<ll, ll>> v(n);

    for (ll i = 0; i < n; ++i)
    {
        cin >> v[i].first >> v[i].second;
    }

    sort(v.begin(), v.end(), [](auto a, auto b)
         { return b.first * a.second + b.second > a.first * b.second + a.second; });

    // for (auto [a, b] : v)
    // {
    //     cout << a << " " << b << "\n";
    // }

    vector<ll> dp(k + 1, -1); // dp[i] = max using i elements
    dp[0] = 1;

    for (ll i = 0; i < n; ++i)
    {
        for (ll j = k; j >= 1; --j)
        {
            if (dp[j - 1] != -1)
            {
                ll val = dp[j - 1] * v[i].first + v[i].second;
                if (val > dp[j])
                {
                    dp[j] = val;
                }
            }
        }
    }
    cout << dp[k];

    return 0;
}
