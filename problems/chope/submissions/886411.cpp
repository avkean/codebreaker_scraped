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
    vector <bool> check(k, 0);
    ll ind = 0;
    ll j = 0;
    while (true) {
        if (ind + vec[j] >= k) {
            break;
        }
        for (ll i = 0; i < vec[j]; i++) {
            ind++;
            check[ind] = 1;
        }
        j++;
        ind++;
    }
    ll one = 0, two = 0;
    check.push_back(1);
    for (ll i = 0; i < k; i++) {
        if (check[i] == 0 && check[i + 1] == 0) {
            two++;
        }
        if (check[i] == 0 && check[i + 1] == 1) {
            one++;
        }
    }
    one -= two;
    for (ll i = j; i < n; i++) {
        if (vec[i] == 1) {
            one--;
        }
        else {
            two--;
        }
        if (one < 0 || two < 0) {
            cout << "No" << endl;
            return 0;
        }
    }
    cout << "Yes" << endl;
    return 0;
}
