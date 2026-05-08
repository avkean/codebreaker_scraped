#include <bits/stdc++.h>
using namespace std;
#define int long long
#define vec vector
#define pint pair<int, int>

int32_t main() {
	int n, t;cin>>n>>t;
    t = min(t, n);
    vec<pint> A(n+1);for(int i=1;i<=n;i++)cin>>A[i].first;for(int i=1;i<=n;i++)cin>>A[i].second;
	
	
	
        sort(A.begin() + 1, A.end(), [](pint a, pint b) {
            return a.second < b.second;
        });
    vec<vec<int>> DP(n+1, vec<int>(n+1,0));
    int ans = 0;
        for (int i = 1; i <= n; i++) {
            ans += A[i].first + A[i].second * t;
        }

    for (int i = 1; i <= n; i++) {
        for(int j = 0; j <= i; j++) {
            DP[i][j] = DP[i-1][j];
            if (j >= 1) DP[i][j] = max(DP[i][j], DP[i-1][j-1] + A[i].first + A[i].second * (j-1));
        }
    }
    cout << ans - DP[n][t];
}
