#include <bits/stdc++.h>
// #pragma GCC optimize("Ofast")
// #pragma GCC target("avx,avx2,fma")
// //#pragma GCC optimization ("O2")
// #pragma GCC optimization ("unroll-loops")
using namespace std;

#define int long long
#define ld long double

#define mp make_pair
// #define f first
// #define s second
#define INF 1000000000000000LL
#define MOD 998244353

typedef pair<int, int> pi;
typedef pair<pi, pi> pipi;
typedef pair<int, pipi> ipipi;
typedef pair<int, pi> ipi;
typedef pair<pi, int> pii;
typedef pair<int, char> pic;
typedef pair<pic, int> spec;

int dp[1005][4200];
void solve(){
    int n, m;
    cin >> n >> m;
    for(int i = 0; i <= m+1; i++) for(int j = 0; j <= (1<<n)+2; j++) dp[i][j] = INF;
    for(int i = 0; i <= m+1; i++) dp[i][0] = 0ll;
    vector<int> weap(m+2);
    vector<int> cost(m+2);
    
    for(int i = 1; i <= m;i++){
        int p;
        cin >> cost[i] >> p;
        int mask = 0;
        for(int j = 0; j < p; j++){
            int x;
            cin >> x;
            x--;
            mask += (1<<x);
        }
        weap[i] = mask;
    }

    for(int i = 1; i <= m; i++){
        for(int j = 0; j < (1<<n); j++){
            
            dp[i][(j|weap[i])] = min({dp[i][(j|weap[i])], dp[i-1][j]+cost[i], dp[i-1][(j|weap[i])]});
            dp[i][j] = min(dp[i-1][j], dp[i][j]);
            //cout << i << " " << j << " " << weap[i] << " " << (j|weap[i]) << " " << dp[i][(j|weap[i])] << endl;
        }
    }

    if(dp[m][(1<<n)-1] == INF) cout << -1 << '\n';
    else cout << dp[m][(1<<n)-1] << '\n';


}
signed main(){

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    //cin >> t;
    //int cnt = 1;
    t = 1;
    //int ans = 0;

    
    while (t--)
    {
        solve();
    }
    //cout << ans << '\n';
}