#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
    string s;
    cin >> s;
    int st = 0;
    for (char c : s) {
        if (c == 'B' && st > 0) {
            st--;
        } else {
            st++;
        }
    }
    cout << st << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}