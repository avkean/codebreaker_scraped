#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ll a; cin>>a;
    ll s=LONG_LONG_MAX,t=0;
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        s=min(s,cn);
        if (s==cn) {
            t++;
        }
    }
    cout << t;
}