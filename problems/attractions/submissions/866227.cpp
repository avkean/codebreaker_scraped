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
    sort(vec.begin(), vec.end());
    vector <ll> pref(n + 1, 0);
    for (ll i = 1; i <= n; i++) {
        pref[i] = vec[i - 1] + pref[i - 1];
    }
    vector <ll> post(n + 1, 0);
    for (ll i = 1; i <= n; i++) {
        post[i] = vec[n - i] + post[i - 1];
    }
    ll res = LLONG_MAX;
    for (ll i = 1; i <= n / 2; i++) {
        if (pref[i] + post[i] >= k) {
            res = min(res, vec[i - 1]);
        }
    }
    if (n % 2 != 0) {
        res = min(res, vec[n / 2]);
    }
    cout << res << endl;
    return 0;
}
