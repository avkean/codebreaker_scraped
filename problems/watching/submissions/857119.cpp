//a word of caution: NEVER Google JOI Watching :O :O :O :O :O :O :O
//a second word of caution: NEVER google JOIG Melons :O :O :O :O :O 
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define space ' '

signed main() {
    int n,p,q; cin >> n >> p >> q;
    vector<int> a(n); for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());
    int l = 0;
    int h = 2e9+5;
    p=min(p,n);
    q=min(q,n);
    while (h-l > 1) {
        int m = (h+l)/2;
        int dp[n+1][p+1]; //use p cameras
        int shor[n]; for (int i = 0; i < n; i++) shor[i]=lower_bound(a.begin(), a.end(), a[i]+m)-a.begin();
        int lon[n]; for (int i = 0; i < n; i++) lon[i]=lower_bound(a.begin(), a.end(), a[i]+2*m)-a.begin();
        //oh ok :O :O :O :O :O :O :O :O :O :O
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= p; j++) dp[i][j]=2e18;
        }
        dp[0][0]=0;
        for (int i = 0; i < n; i++) {
            for (int j =0; j <= p; j++) {
                if (dp[i][j] > q) continue;
                if (j+1 <= p) {
                    dp[shor[i]][j+1] = min(dp[shor[i]][j+1], dp[i][j]);
                    
                }
                dp[lon[i]][j] = min(dp[lon[i]][j], dp[i][j]+1);
            }
        }
        int ans = q+100;
        for (int i = 0; i <= p; i++) ans = min(ans, dp[n][i]);

        if (ans > q) l = m;
        else h = m;
    }
    cout << l+1;
}