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
    priority_queue <ll> que;
    for (ll i = 0; i < k; i++) {
        que.push(vec[i]);
    }
    ll cur = LLONG_MAX;
    ll res = 0;
    ll j = k;
    while (!que.empty()) {
        ll a = que.top();
        que.pop();
        if (a > cur) continue;
        cur = a;
        res++;
        if (j < n) {
            que.push(vec[j]);
            j++;
        }
    }
    cout << res << "\n";
    return 0;
}
