#include <bits/stdc++.h>
using namespace std;
#define int long long
int32_t main() {
    int l, r; cin >> l >> r;
    vector<pair<int,int>> v;
    for (int i = 0; i < r; i++) {
        int n; cin >> n;
        int a[n];
        int gap = l;
        for (int j = 0; j < n; j++) {
            cin >> a[j];
            gap -= a[j];
        }
        int psum = 0;
        for (int j = 0; j < n; j++) {
            if (gap < a[j]) {
                v.push_back({psum + gap, psum + a[j]});
            }
            psum += a[j];
        }
    }
    sort(v.begin(), v.end());
    int e = -1;
    int ans = 0;
    for (pair<int,int> p : v) {
        if (p.first >= e) {
            e = p.second;
            ans += (p.second - p.first);
        }
        else if (p.second > e) {
            ans += (p.second - e);
            e = p.second;
        }
    }
    cout << ans;
}