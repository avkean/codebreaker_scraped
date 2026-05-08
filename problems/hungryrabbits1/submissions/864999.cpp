#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ll n;
    cin >> n;
    vector<ll> c(n);
    for (ll i = 0; i < n; ++i) cin >> c[i];

    ll ans = 0;
    for (ll i = 0; i < n; ++i) {
        if (c[i] == 0) continue;
        ll delay = max(i, n - 1 - i);  // distance to nearest end
        ans = max(ans, c[i] + delay);
    }

    cout << ans << "\n";
}