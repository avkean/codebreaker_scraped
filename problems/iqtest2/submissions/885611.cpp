#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
    ll p, k;
    cin >> p >> k;
    if (k == 0) {
        cout << 0 << "\n";
    } else {
        if (k % (p - 1) == 0) {
            cout << p - 1 << "\n";
        } else {
            cout << 0 << "\n";
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}