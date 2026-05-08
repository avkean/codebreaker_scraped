#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000
#define MOD 998244353

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, m, l, r;
    cin >> n >> m >> l >> r;
    int a[n+1], c[n], pc[n], dp[n+1];
    memset(dp, 0, sizeof(dp));
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i < n; i++) cin >> c[i];
    pc[0] = 0;
    for(int i = 1; i < n; i++) pc[i] = pc[i-1]+c[i];
    int cnt[m+1], cnt2[m+1], nl = 0, nr = 0, li = 1, ri = 1; // li-i r distinct, ri-i l distinct
    memset(cnt, 0, sizeof(cnt));
    memset(cnt2, 0, sizeof(cnt2));
    multiset<int> s;
    for(int i = 1; i <= n; i++) {
        if(cnt[a[i]] == 0) nr++;
        cnt[a[i]]++;
        while(nr >= l) {
            cnt[a[ri]]--;
            if(cnt[a[ri]] == 0) nr--;
            s.insert(dp[ri-1]-pc[ri-1]);
            ri++;
        }
        if(cnt2[a[i]] == 0) nl++;
        cnt2[a[i]]++;
        while(nl > r) {
            cnt2[a[li]]--;
            if(cnt2[a[li]] == 0) nl--;
            s.erase(s.find(dp[li-1]-pc[li-1]));
            li++;
        }
        if(s.size()) dp[i] = pc[i-1] + *s.begin();
        else dp[i] = INF;
    }
    cout << (dp[n]<INF?dp[n]:-1) << '\n';
}
