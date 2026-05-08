#include <bits/stdc++.h>
using namespace std;
#define int long long
int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n, m;
    cin >> n >> m;
    int c[n], cur[m+1], sm=0, nxt;
    for (int i=0; i<n; i++) cin >> c[i];
    sort (c, c+n);
    memset(cur, 0, sizeof(cur));
    for (int i=n-1; i>=0; i--) {
        if (cur[0]>=0) nxt=0;
        else nxt++;
        if (nxt>m) nxt=0;
        sm+=cur[nxt];
        cur[nxt]+=c[i];
    } 
    cout << sm << "\n";
    return 0;
}