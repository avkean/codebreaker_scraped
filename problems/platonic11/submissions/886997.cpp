#include <bits/stdc++.h>
#include <cmath>
using namespace std;

typedef long long ll;

int main() {
    ll a,b; cin>>a>>b;
    ll s=0,t=1,u=2,m=676767676;
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        s=(s+cn)%m;
    }
    while (b!=0) {
        if (b%2==1) {
            t=(t*(u%m))%m;
        }
        b/=2;
        u=(u*u)%m;
    }
    cout << (s*t)%m;
}