#include <bits/stdc++.h>
#include <cmath>
using namespace std;

typedef long long ll;

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
    ll a; cin>>a;
    ll n=0; bool zero=false;
    ll b[a];
    for (ll i=0; i<a; i++) {
        cin>>b[i];
        if (b[i]<0) {
            n++;
        } else if (b[i]==0) {
            zero=1;
        }
        b[i]=abs(b[i]);
    } sort(b,b+a);
    ll s=0;
    if (zero==1 || n%2==0) {
        for (ll i=0; i<a; i++) {
            s+=b[i];
        }
    } else if (n%2==1) {
        for (ll i=0; i<a; i++) {
            if (i==0) {
                s+=-b[i];
            } else {
                s+=b[i];
            }
        }
    }
    cout << s;
}