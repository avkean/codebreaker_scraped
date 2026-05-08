#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, m;
    cin >> n >> m;
    vector <ll> vec;
    ll res = 0;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back(a);
        res += a;
    }
    sort(vec.begin(), vec.end());
    vector <pair <ll, ll>> dis;
    for (ll i = 0; i < m; i++) {
        ll a, b;
        cin >> a >> b;
        dis.push_back({a, b});
    }
    sort(dis.begin(), dis.end());
    ll ind = 0;
    priority_queue <ll> que;
    for (ll i = 0; i < n; i++) {
        //cout << "i: " << i << endl;
        //cout << "added: " << endl;
        while (ind < m && dis[ind].f <= vec[i]) {
            que.push(dis[ind].s);
            //cout << dis[ind].s << endl;
            ind++;
        }
        if (!que.empty()) {
            res -= que.top();
            //cout << "choice: " << que.top() << endl;
            que.pop();
        }
    }
    cout << res << "\n";
    return 0;
}
