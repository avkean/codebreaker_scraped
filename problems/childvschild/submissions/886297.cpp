#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    priority_queue <pair <ll, ll>> que;
    vector <bool> check (n, 0);
    vector <ll> vec1, vec2;
    for (ll i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;
        que.push({a + b, i});
        vec1.push_back(a);
        vec2.push_back(b);
    }
    ll x = 0, y = 0;
    for (ll i = 0; i < n; i++) {
        ll a = que.top().f, b = que.top().s;
        if (i % 2 == 0) {
            x += vec1[b];
        }
        else {
            y += vec2[b];
        }
        que.pop();
    }
    cout << x - y << endl;
    return 0;
}
