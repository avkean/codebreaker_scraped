#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    long long lp = 0, lq = 1, rp = -1, rq = 1;

    for (int i = 0; i < n-1; i++) {
        long long da = a[i]-a[i+1], db = b[i]-b[i+1];
        if (da == 0 && db == 0)  { cout << "NO\n"; return 0; }
        if (da >= 0 && db >= 0) continue;
        if (da <= 0 && db <= 0) { cout << "NO\n"; return 0; }
        if (da > 0) {
            long long p = -db, q = da;
            if (lp*q < p*lq) { lp = p; lq = q; }
        } else {
            long long p = db, q = -da;
            if (rp == -1 || rp*q > p*rq) { rp = p; rq = q; }
        }
    }

    if (rp == -1) { cout << "YES\n"; return 0; }
    cout << (lp*rq < rp*lq ? "YES" : "NO") << "\n";
    return 0;
}