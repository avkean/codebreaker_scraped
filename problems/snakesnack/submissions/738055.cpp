//oops
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb(a) push_back(a)
#define pp pop_back
#define mp(a, b) make_pair(a, b)
int32_t main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    int a[2*n], x[n], y[n], sm=0, indx=2*n-1, xindx=n-1, yindx=0;
    for (int i=0; i<2*n; i++) {cin >> a[i]; sm+=a[i];}
    sort(a, a+2*n);
    sm-=a[0]+a[1];
    int mx=sm/2+1; bool dp[2*n][n][mx];
    x[0]=a[0]; y[n-1]=a[1];
    memset(dp, 0, sizeof(dp));
    dp[1][0][0]=1;
    for (int i=2; i<2*n; i++) {
        for (int j=1; j<n; j++) {
            for (int k=0; k<mx; k++) {
                dp[i][j][k]=dp[i-1][j][k];
                if (k>=a[i] && !dp[i][j][k]) dp[i][j][k]=dp[i-1][j-1][k-a[i]];
            }
        }
    }
    for (int k=mx-1; k>=0; k--) if (dp[2*n-1][n-1][k]) {
        int t=k, cnt=n-1;
        for (int i=2*n-1; i>0; i--) {
            if (dp[i-1][cnt][t]) {
                x[xindx]=a[i];
                xindx--;
            }
            else {
                y[yindx]=a[i];
                yindx++;
                t-=a[i];
                cnt--;
            }
        }
        for (int i=0; i<n; i++) cout << x[i] << " ";
        cout << "\n";
        for (int i=0; i<n; i++) cout << y[i] << " ";
        cout << "\n";
        return 0;
    }
}