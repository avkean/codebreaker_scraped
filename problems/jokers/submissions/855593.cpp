#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef vector<int> veci;
typedef vector<ll> vecll;
#define fi first
#define se second
#define vec vector
#define pq priority_queue

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0);
    ll tc, cnt=0, ans=0;
    cin >> tc;
    while (tc--) {
        cnt++;
        ll n, m, x;
        cin >> n >> m >> x;
        ll chips[n+1], mult[m+1], i;
        for (i=1; i<=n; i++) cin >> chips[i];
        for (i=1; i<=m; i++) cin >> mult[i];
        sort(chips+1, chips+n+1, greater<ll>());
        sort(mult+1, mult+m+1, greater<ll>());
        ll psc[n+1]={1}, psm[m+1]={1};
        for (i=1; i<n+1; i++) {
            psc[i] = chips[i] + psc[i-1];
        }
        for (i=1; i<m+1; i++) {
            psm[i] = mult[i] + psm[i-1];
        }
        if ((psc[n]) * (psm[m]) < x) {
            ans -= cnt;
            continue;
        }
        ll lo=0, hi=m+n;
        while (lo != hi) {
            ll g = (lo+hi)/2;
            ll maxscore = 1;
            for (i=0; i<=g; i++) {
                if (i<0 || g-i<0 || i>n || g-i>m) continue;
                maxscore = max(maxscore, (psc[i]) * (psm[g-i]));
            }
            if (maxscore < x) {
                lo = g+1;
            } else {
                hi = g;
            }
        }
        ans += cnt * lo;
    }
    cout << ans;
    return 0;
}