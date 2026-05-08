#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 2e5 + 5;
const int INF = 1e18;
const int beeg = 1e9;
bool dbg = false;
int DP[16][140];
int lt(int x, int sm){
    string S = to_string(x);
    int cur = 0;
    int res = 0;
    int k = S.length();
    for(int i=0;i<k;i++){
        for(int j=0;j<S[i]-'0';j++){
            int ncur = cur + j;
            if(ncur <= sm) res += DP[k-1-i][sm-ncur];
        }
        cur += S[i] - '0';
    }
    return res;
}
main(){
    memset(DP[0], 0, sizeof(DP[0]));
    DP[0][0] = 1;
    for(int i=1;i<16;i++){
        for(int j=0;j<=135;j++){
            DP[i][j] = 0;
            for(int k=0;k<=9;k++){
                if(j >= k) DP[i][j] += DP[i-1][j-k];
            }
        }
    }
    int A, B, S;
    cin >> A >> B >> S;
    cout << lt(B+1, S) - lt(A, S) << '\n';
    int l = A;
    int r = B;
    int x = lt(A, S);
    while(r > l){
        int m = (l + r) >> 1;
        if(lt(m+1, S) > lt(A, S)) r = m;
        else l = m + 1;
    }
    cout << l;
}   