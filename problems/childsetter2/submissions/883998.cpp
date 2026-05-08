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
    ll res = 0;
    for (ll i = 0; i < n; i++) {
        if (k >= vec[i]) {
            res += vec[i] + 1;
            k -= vec[i];
        }
        else {
            break;
        }
    }
    res += k;
    cout << res << "\n";
    return 0;
}
