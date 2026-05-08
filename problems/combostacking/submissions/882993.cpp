#include <bits/stdc++.h>
#include <cmath>
using namespace std;

typedef long long ll;

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
    ll a,b,c; cin>>a>>b>>c;
    if (c==1) {
        cout << (b*(b+1))/2;
    } else {
        ll m=a%(b+1);
        ll n=a/(b+1);
        cout << n*(b*(b+1))/2+(m*(m+1))/2;
    }
}