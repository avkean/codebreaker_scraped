#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    vector <ll> vec;
    ll add = 0;
    ll res = 1;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        a += add;
        if (a % 2 == 0) {
            add = a / 2;
        }
        else {
            res = 0;
        }
    }
    if (res == 1) {
        cout << "YES" << endl;
    }
    else {
        cout << "NO" << endl;
    }
    return 0;
}
