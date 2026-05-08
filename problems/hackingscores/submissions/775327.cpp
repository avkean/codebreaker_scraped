#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios_base::sync_with_stdio(false); 
    cin.tie(NULL);
    ll n, t, g, k;
    cin >> n >> t >> g >> k;
    vector<ll> v(n + 1);
    v[0] = LLONG_MAX;
    for (ll i = 1; i <= n; i++){
        cin >> v[i];
    }
    ll pan = v[n];
    ll idxpan = 0;
    sort(v.begin() + 1, v.end(), greater<ll>());
    for (ll i = 1; i <= n; i++){
        if (v[i] == pan) {
            idxpan = i;
            break;
        }
    }
    ll finalpan = pan + (t*k);
    ll timeneeded = 0;
    for (ll i = g; i <= idxpan - 1; i++){
        if (v[i] - finalpan > 0) timeneeded += (v[i] - finalpan + k - 1) / k;
        else continue;
    }
    if (timeneeded > t) cout << "Time to cry forever!";
    else cout << "Gold medal is mine!";
}