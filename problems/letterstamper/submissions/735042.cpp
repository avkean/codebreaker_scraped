#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(0) cout << #x << " is " << x << endl;
const int INF = 1e18;
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 5e5 + 5;
int A[305];
int DP[305][305][27];
int calc(int l, int r, int bot){
    if(DP[l][r][bot] != -1) return DP[l][r][bot];
    if(l > r) return 0;
    DP[l][r][bot] = INF;
    if(A[l] == bot){
        DP[l][r][bot] = calc(l+1, r, bot);
    } 
    else{
        for(int k=l;k<=r;k++){
            DP[l][r][bot] = min(DP[l][r][bot], 1 + calc(l+1, k, A[l]) + calc(k+1, r, bot)); 
        }
    }
    debug(DP[l][r][bot])
    return DP[l][r][bot];
}
main(){
    string S;
    cin >> S;
    int N = S.length();
    for(int i=0;i<N;i++) A[i] = S[i] - 'A';
    memset(DP, -1, sizeof(DP));
    debug(calc(0, N-1, 26))
    cout << N + 2 * calc(0, N-1, 26);
}