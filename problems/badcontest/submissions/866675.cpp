#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    vector <ll> vec;
    ll sum = 0;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        sum += a;
    }
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back(a);
    }
    sort(vec.begin(), vec.end());
    ll median = vec[(n / 2)];
    if (sum >= median) {
        cout << "Yes" << endl;
    }
    else {
        cout << "No" << endl;
    }
    return 0;
}
