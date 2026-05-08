#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin >> n >> m;
    int mx = 0;
    int r = 0;
    vector <int> v (n);
    vector <int> v2 (n);
    vector <int> v3 (n + 1, 0);
    for (int i = 0; i < n; i++){
        cin >> v[i];
    }
    sort (v.begin(), v.end());
    for (int i = 0; i < n; i++) {
        while (r < n && v[r] - v[i] <= m){
            r += 1;
        }
        v2[i] = r - i;
    }
    for (int i = n - 1; i >= 0; i--) {
        v3[i] = max(v3[i + 1], v2[i]);
    }
    for (int i = 0; i < n; i++) {
        mx = max(mx, v2[i] + v3[i + v2[i]]);
    }
    cout << mx << endl;
}
