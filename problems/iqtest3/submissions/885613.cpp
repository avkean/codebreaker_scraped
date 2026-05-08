#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int a = (2 * i) % n;
        int b = (2 * i + 1) % n;
        a++;
        b++;
        cout << a << " " << b << "\n";
    }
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