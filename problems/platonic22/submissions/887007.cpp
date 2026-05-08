#include <bits/stdc++.h>
#include <cmath>
using namespace std;

typedef long long ll;

int main() {
    ll a; cin>>a;
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        cout << (cn/13)*60*12+(cn%13)*60 << '\n';
    }
}