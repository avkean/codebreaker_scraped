#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 9;
using namespace std;
const int maxN = 2e5+5;
const int INF = 5e18;
const int beeg = 1e9;
bool dbg = false;
main(){
    int N;
    cin >> N;
    int L[N];
    for(int i=0;i<N;i++) cin >> L[i];
    string S;
    cin >> S;
    int ce = 0;
    bool happi = false;
    int amt = 0;
    int ans = 0;
    for(int i=0;i<N;i++){
        if(S[i] == 'G'){
            ce += L[i];
            amt += 2 * L[i];
            ans += 5 * L[i];
        }
        else if(S[i] == 'W'){
            happi = true;
            ce += L[i];
            ans += 3 * L[i];
        }
        else{
            ce -= L[i];
            ans += L[i];
            if(ce < 0){
                ans -= (happi ? 3 * ce : 5 * ce);
                ce = 0;
            }
        }
        amt = min(amt, ce);
    }
    ans -= amt * 2;
    ans -= (ce - amt);
    cout << ans;
}