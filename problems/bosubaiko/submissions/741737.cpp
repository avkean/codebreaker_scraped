#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 2e5 + 5;
const int INF = 1e18;
const int beeg = 1e9;
const int maxP = 1e7 + 5;
bool dbg = true;
main(){
    int T;
    cin >> T;
    while(T--){
        string S;
        cin >> S;
        int N = S.length();
        int X[N];
        for(int i=0;i<N;i++) X[i] = (S[i] == 'D');
        int DP[N][8];
        bool ok[8];
        memset(ok, 1, sizeof(ok));
        ok[1] = 0;
        ok[6] = 0;
        int guy = X[0] + 2 * X[1] + 4 * X[2];
        for(int i=0;i<8;i++){
            DP[2][i] = (ok[i] ? __builtin_popcount(guy ^ i) : INF);
        }
        for(int i=3;i<N;i++){
            for(int j=0;j<8;j++){
                int x = j / 4;
                if(!ok[j]){
                    DP[i][j] = INF;
                    continue;
                }
                DP[i][j] = (x ^ X[i]);
                int k = j % 4;
                DP[i][j] += min(DP[i-1][k*2+1], DP[i-1][k*2]);
            }
        }
        cout << *min_element(DP[N-1], DP[N-1]+8) << '\n';
    }

}   