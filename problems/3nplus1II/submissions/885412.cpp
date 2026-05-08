#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
    ll n, target;
    if (!(cin >> n >> target)) return;
    
    for (int i = 1; i < target; i++) {
        if (n == 1) {
            cout << -1 << "\n";
            return;
        }
        if (n % 2 != 0) {
            n = 3 * n + 1;
        } else {
            n /= 2;
        }
    }
    cout << n << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}