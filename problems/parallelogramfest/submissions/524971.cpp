#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q;
    cin >> n >> q;
    int v[n + 1], e[n + 1], c[n + 1], psve[n + 1], psec[n + 1], pscv[n + 1], minve[n + 1], maxve[n + 1], minec[n + 1], maxec[n + 1], mincv[n + 1], maxcv[n + 1];
    for(int i = 1; i <= n; i++) cin >> v[i];
    for(int i = 1; i <= n; i++) cin >> e[i];
    for(int i = 1; i <= n; i++) cin >> c[i];
    psve[0] = 0;
    psec[0] = 0;
    pscv[0] = 0;
    for(int i = 1; i <= n; i++) {
        psve[i] = psve[i - 1] + v[i] * e[i];
        psec[i] = psec[i - 1] + e[i] * c[i];
        pscv[i] = pscv[i - 1] + c[i] * v[i];
    }
    minve[0] = 0;
    minec[0] = 0;
    mincv[0] = 0;
    for(int i = 1; i <= n; i++) {
        minve[i] = min(minve[i - 1], psve[i]);
        minec[i] = min(minec[i - 1], psec[i]);
        mincv[i] = min(mincv[i - 1], pscv[i]);
    }
    maxve[n] = psve[n];
    maxec[n] = psec[n];
    maxcv[n] = pscv[n];
    for(int i = n - 1; i > 0; i--) {
        maxve[i] = max(maxve[i + 1], psve[i]);
        maxec[i] = max(maxec[i + 1], psec[i]);
        maxcv[i] = max(maxcv[i + 1], pscv[i]);
    }
    for(int brian = 0; brian < q; brian++) {
        int k, m = INT_MAX, M = INT_MIN, valve, valec, valcv;
        cin >> k;
        int a[k];
        for(int i = 0; i < k; i++) {
            cin >> a[i];
            m = min(m, a[i]);
            M = max(M, a[i]);
        }
        valve = maxve[M] - minve[m - 1];
        valec = maxec[M] - minec[m - 1];
        valcv = maxcv[M] - mincv[m - 1];
        cout << max(valve, max(valec, valcv)) << " ";
    }
}