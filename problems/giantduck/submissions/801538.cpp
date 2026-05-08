#include <bits/stdc++.h>
// #pragma GCC optimize("Ofast")
// #pragma GCC target("avx,avx2,fma")
// //#pragma GCC optimization ("O2")
// #pragma GCC optimization ("unroll-loops")
using namespace std;

#define int long long
#define ld long double
#define ull unsigned long long
#define mp make_pair
// #define f first
// #define s second
#define INF 1000000000000000LL
#define MOD 10000007
#define MOD_PHI 9988440

typedef pair<int, int> pi;
typedef pair<pi, pi> pipi;
typedef pair<int, pipi> ipipi;
typedef pair<int, pi> ipi;
typedef pair<pi, int> pii;
typedef pair<int, char> pic;
typedef pair<pic, int> spec;

int dp[55][55];
int bnd[55][55];

int fast_expo(int x, int p){
    if(p == 0) return 1;
    if(p%2 == 0){
        return (fast_expo(x, p/2)%MOD * fast_expo(x, p/2)%MOD)%MOD;
    } else {
        return (fast_expo(x, p-1)%MOD * x%MOD)%MOD;
    }
}

void solve(){
    ull n;
    cin >> n;
    for(int i = 0; i < 55; i++) dp[i][0] = 1;
    dp[0][0] = 1;

    for(int i = 1; i < 55; i++){
        for(int j = 1; j <= i; j++){
            dp[i][j] = (dp[i-1][j-1]%MOD_PHI + dp[i][j]%MOD_PHI)%MOD_PHI;
            dp[i][j] = ((dp[i-1][j]%MOD_PHI)%MOD_PHI + dp[i][j]%MOD_PHI)%MOD_PHI;
        }
    }

    // for(int i = 0; i < 5; i++){
    //     for(int j = 0; j <= 5; j++){
    //         cout << "dp[" << i << "][" << j << "] = " << dp[i][j] << '\t';
    //     }
    //     cout << endl;
    // }
    
    int one_cnt = 0;
    int ans = 1;
    vector<int> bases(55, 0);

    for(int i = 53; i >= 0; i--){
        //cout << "DEBUG " << i << endl;
        if((n>>i)&1){
            for(int j = 0; j <= i; j++){
                //cout << "DEBUG2 " << j << endl;
                bases[j+one_cnt] = (bases[j+one_cnt]%MOD_PHI + dp[i][j]%MOD_PHI)%MOD_PHI;
            }
            one_cnt++;
        }
        
    }

    bases[one_cnt] = (bases[one_cnt]%MOD_PHI + 1)%MOD_PHI;

    //cout << "DEBUG3: " << "HERE" << endl;

    for(int i = 1; i < 55; i++){
        //cout << "DEBUG4: " << i << " " << bases[i] << " " << ans << endl;
        ans = (ans%MOD * fast_expo(i, bases[i])%MOD)%MOD;
    }
    cout << ans%MOD << '\n';
}

signed main(){

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    //cin >> t;
    //int cnt = 1;
    t = 1;
    memset(dp, 0, sizeof(dp));
    memset(bnd, 0, sizeof(bnd));
    //int ans = 0;

    
    while (t--)
    {
        solve();
    }
    //cout << ans << '\n';
}