#include <bits/stdc++.h>
#include <cmath>
using namespace std;

typedef long long ll;

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
    ll a; cin>>a;
    if (a>=1900) {
        cout << "Division 1";
    } else if (a>=1600) {
        cout << "Division 2";
    } else if (a>=1400) {
        cout << "Division 3";
    } else  {
        cout << "Division 4";
    }
}