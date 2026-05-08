// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    vector<pair<ll,ll>> v(n);
    for (ll i = 0; i < n; i++) {
        cin >> v[i].second;
        cin >> v[i].first;
    }
    sort(v.begin(), v.end());
    ll count = 1;
    ll m = v[0].first;
    for (ll i = 1; i < n; i++) {
 //       cout << v[i].first << " " << v[i].second << "\n";
        if (m <= v[i].second) {
            m = v[i].first;
            count += 1;
        }
    }
    cout << count;

    

}
