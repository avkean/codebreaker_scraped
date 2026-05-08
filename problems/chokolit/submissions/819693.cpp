#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

signed main() {
	ll a,b; cin>>a>>b;
    deque<ll> c,d;
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        c.push_back(cn);
    }
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        d.push_back(cn);
    }
	sort(c.begin(),c.end());
	sort(d.begin(),d.end(),greater<ll>());
    ll s=-1;
    while (!c.empty() && !d.empty()) {
        if (c.front()+d.front()<=b) {
            s=max(s,c.front()+d.front());
            if (c.front()+d.front()<b) {
                c.pop_front();
            } else {
                cout << b; return 0;
            }
        } else {
            d.pop_front();
        }
    }
    if (s) {
        cout << s;
    } else {
        cout << -1;
    }
}