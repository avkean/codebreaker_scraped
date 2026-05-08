#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, m;
    cin >> n >> m;
    vector <ll> vec;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        if (a % 2 == 0) {
            vec.push_back(a);
        }
    }
    sort(vec.rbegin(), vec.rend());
    ll res = 0;
    for (ll i = 0; i < m; i++) {
        if (i >= vec.size()) {
            break;
        }
        res += vec[i];
    }
    cout << res << "\n";
    return 0;
}
