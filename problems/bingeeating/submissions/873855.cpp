#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second

bool comp (pair <ll, ll> a, pair <ll, ll> b) {
    if (a.s == b.s) {
        return a.f < b.f;
    }
    return a.s < b.s;
}

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, m, k;
    cin >> n >> m >> k;
    vector <pair <ll, ll>> vec;
    vector <pair <ll, ll>> take;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back({a, i});
    }
    sort(vec.begin(), vec.end());
    ll days = (k / m);
    if (k % m != 0) days++;
    ll mx = LLONG_MIN;
    for (ll i = 0; i < days; i++) {
        take.push_back(vec[i]);
        mx = max(mx, vec[i].f);
    }
    sort(take.begin(), take.end(), comp);

    ll res = 0;
    ll temp = 0;
    ll add = 0;
    for (ll i = 0; i < take.size(); i++) {
        //cout << i << endl;
        if (i == take.size() - 1) {
            res += (k - add) * (take[i].f + add);
        }
        else {
            res += m * (take[i].f + add);
            add += m;
        }
        //cout << res << " " << add << endl;
    }
    //
    bool chk = 0;
    add = 0;
    temp = 0;
    //cout << endl;
    //cout << "check max " << take[take.size() - 1].f << endl;
    for (ll i = 0; i < take.size(); i++) {
        //cout << i << endl;
        if (take[i].f == mx && chk == 0) {
            chk = 1;
            temp += (k - (days - 1) * m) * (take[i].f + add);
            add += (k - (days - 1) * m);
            //cout << "used" << endl;
        }
        else {
            temp += m * (take[i].f + add);
            add += m;
        }
        //cout << temp << " " << add << endl;
    }
    cout << min(res, temp) << endl;
    return 0;
}
