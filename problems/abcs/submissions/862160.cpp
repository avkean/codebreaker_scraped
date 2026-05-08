#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    if (n == 1) {
        string s;
        cin >> s;
        if (s == "a") {
            cout << "aa" << endl;
        }
        else {
            cout << "a" << endl;
        }
        return 0;
    }
    vector <ll> vec;
    for (ll i = 0; i < n; i++) {
        string s;
        cin >> s;
        ll chk = 1;
        for (ll i = 0; i < s.size(); i++) {
            if (s[i] != 'a') {
                chk = 0;
                break;
            }
        }
        if (chk == 1) {
            vec.push_back(s.size());
        }
    }
    if (vec.size() == 0) {
        cout << "a" << endl;
        return 0;
    }
    sort(vec.begin(), vec.end());
    ll ind = 0;
    for (ll i = 1; i <= vec[vec.size() - 1]; i++) {
        if (ind >= vec.size()) break;
        if (i < vec[ind]) {
            for (ll j = 0; j < i; j++) cout << "a";
            cout << endl;
            break;
        }
        else {
            ind++;
        }
    }
    for (ll i = 0; i <= vec[vec.size() - 1]; i++) cout << "a";
    cout << endl;
    return 0;
}
