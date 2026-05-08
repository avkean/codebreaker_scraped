#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, m;
    cin >> n >> m;

    vector<pair<ll, ll>> v(n);

    for (ll i = 0; i < n; ++i)
    {
        ll a, b;
        cin >> a >> b;
        v[i] = {a - b, a + b};
    }

    sort(v.begin(), v.end(), [](auto &a, auto &b)
         { return a.second < b.second; });

    ll ans = 0;
    ll cur = LLONG_MIN;

    for (auto &[l, r] : v)
    {
        if (cur < l)
        {
            ++ans;
            cur = r;
        }
    }

    cout << ans << "\n";

    return 0;
}
