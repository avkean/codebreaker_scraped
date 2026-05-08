#include <bits/stdc++.h>

using namespace std;

#define int long long
#define INF 1e18

void solve() {
    int n;
    cin >> n;

    int sum = 0, pos = 0;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
        pos += (a[i] > 0);
    }

    if (pos < 2) {
        sort(a.rbegin(), a.rend());
        cout << a[0] + a[1];
        return;
    }

    vector<int> l(n), r(n);

    int cur = 0, mx = 0;
    for (int i = 0; i < n; i++) {
        cur = max(cur + a[i], a[i]);
        mx = max(mx, cur);
        l[i] = mx;
    }
    cur = 0, mx = 0;
    for (int i = n - 1; i >= 0; i--) {
        cur = max(cur + a[i], a[i]);
        mx = max(mx, cur);
        r[i] = mx;
    }

    int ans1 = 0;
    for (int i = 1; i < n; ++i) {
        ans1 = max(ans1, l[i - 1] + r[i]);
    }

    int mn = INF;
    cur = 0;
    for (int i = 0; i < n; i++) {
        cur = min(cur + a[i], a[i]);
        mn = min(mn, cur);
        l[i] = mn;
    }
    cur = 0, mn = INF;
    for (int i = n - 1; i >= 0; i--) {
        cur = min(cur + a[i], a[i]);
        mn = min(mn, cur);
        r[i] = mn;
    }

    int ans2 = INF;
    for (int i = 1; i < n; i++) {
        ans2 = min(ans2, l[i - 1] + r[i]);
    }
    ans2 = sum - ans2;

    cout << max(ans1, ans2);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
