#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, k;
    cin >> n >> k;
    vector <ll> vec;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back(a);
    }
    ll mn = LLONG_MIN, mx = LLONG_MIN;
    ll j = 0;
    for (ll i = 0; i < k; i++) {
        mx = max(mx, vec[i]);
    }
    ll res = LLONG_MAX;
    for (ll i = k - 1; i < n; i++) {
        ll a = vec[i];
        ll b = vec[i - (k - 1)];
        ll dis = a - b;
        if (a * b < 0) {
            dis += min(abs(a), abs(b));
        }
        if (0 < b) {
            dis += b;
        }
        if (a < 0) {
            dis += abs(a);
        }

        res = min(res, dis);
    }
    cout << res << "\n";
    return 0;
}
