#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, m;
    cin >> n >> m;
    m++;
    vector <ll> vec;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back(a);
    }
    sort(vec.rbegin(), vec.rend());
    priority_queue <ll> que;
    for (ll i = 0; i < m; i++) {
        que.push(0);
    }
    ll res = 0;
    for (ll i = 0; i < n; i++) {
        ll a = que.top();
        res += a;
        a += vec[i];
        que.pop();
        que.push(a);
    }
    cout << res << endl;
    return 0;
}
