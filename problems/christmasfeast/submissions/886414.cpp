#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    if (n % 2 == 0) {
        cout << "No" << endl;
        return 0;
    }
    cout << "Yes" << endl;
    cout << 0 << " ";
    for (ll i = 1; i < n; i++) {
        cout << n - i << " ";
    }
    cout << endl;
    return 0;
}
