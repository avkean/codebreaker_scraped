#include <bits/stdc++.h>
#include <cmath>
using namespace std;

typedef long long ll;

int main() {
    ll a; cin>>a;
    ll s=0,p=0,q=0;
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        if (p==0) {
            p=cn;
            q=1;
        } else if (cn!=p) {
            s+=(q*(q+1))/2;
            p=cn;
            q=1;
        } else {
            q++;
        }
    }
    s+=(q*(q+1))/2;
    cout << s;
}