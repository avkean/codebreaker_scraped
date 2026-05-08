#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n, m;
vector <vector <ll>> vec;

bool check (ll mid) {
    bool have = 0;
    vector <ll> mx(m, 0);
    for (ll i = 0; i < n; i++) {
        ll ct = 0;
        for (ll j = 0; j < m; j++) {
            mx[j] = max(mx[j], vec[i][j]);
            if (vec[i][j] >= mid) {
                ct++;
            }
        }
        if (ct > 1) have = 1;
    }
    for (auto i : mx) {
        if (i < mid) {
            return 0;
        }
    }
    if (have == 1) return 1;
    return 0;
}


int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n >> m;
    vec.resize(n, vector <ll> (m, 0));
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < m; j++) {
            ll a;
            cin >> a;
            vec[i][j] = a;
        }
    }
    ll l = 1, r = 1e9 + 1, res = -1;
    while (l <= r) {
        ll mid = (l + r) / 2;
        bool chk = check(mid);
        //cout << mid << " " << chk << endl;
        if (!chk) {
            r = mid - 1;
        }
        else {
            l = mid + 1;
            res = mid;
        }
    }
    cout << res << "\n";
    return 0;
}
