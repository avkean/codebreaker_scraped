#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, q;
    cin >> n >> q;
    vector <pair <ll, ll>> vec;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back({a, i + 1});
    }
    sort(vec.begin(), vec.end());
    ll temp = LLONG_MAX;
    vector <ll> price;
    for (ll i = 0; i < n; i++) {
        price.push_back(vec[i].f);
        temp = min(temp, vec[i].s);
        vec[i].s = temp;
    }
    while (q--) {
        ll a;
        cin >> a;
        ll res = upper_bound(price.begin(), price.end(), a) - price.begin() - 1;
        if (res < 0) {
            cout << -1 << " ";
            continue;
        }
        cout << vec[res].s << " ";
    }
    return 0;
}
