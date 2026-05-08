#include <bits/stdc++.h>
#include <cmath>
using namespace std;

typedef long long ll;

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
    ll a; cin>>a;
    vector<ll> b,c,d(a),e(a);
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        b.push_back(cn);
    }
    for (ll i=0; i<a; i++) {
        while (!c.empty()&&b[c.back()]>b[i]) {
            c.pop_back();
        }
        if (c.empty()) {
            d[i]=i+1;
        } else {
            d[i]=(i+2)-(c.back()+2);
        }
        c.push_back(i);
    }
    reverse(b.begin(),b.end());
    c.clear();
    for (ll i=0; i<a; i++) {
        while (!c.empty()&&b[c.back()]>b[i]) {
            c.pop_back();
        }
        if (c.empty()) {
            e[i]=i+1;
        } else {
            e[i]=(i+2)-(c.back()+2);
        }
        c.push_back(i);
    }
    reverse(e.begin(),e.end());
    reverse(b.begin(),b.end());
    /*for (auto i:d) {
        cout << i << ' ';
    } cout << '\n';
    for (auto i:e) {
        cout << i << ' ';
    } cout << '\n';*/
    ll s=0;
    for (auto i=0; i<a; i++) {
        s+=(d[i]*e[i])*b[i];
    }
    cout << s;
}