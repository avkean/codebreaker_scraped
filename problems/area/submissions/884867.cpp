#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
    int n;
    cin >> n;
    ll total_area = 0;
    for (int i = 0; i < n; ++i) {
        ll a, b;
        cin >> a >> b;
        total_area += a * b;
    }
    cout << total_area << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}