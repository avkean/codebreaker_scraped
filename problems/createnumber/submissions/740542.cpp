#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 1e5 + 5;
const int INF = 1e18;
const int beeg = 1e9;
bool dbg = true;
main(){
    int N;
    int C[10];
    cin >> N;
    for(int i=1;i<10;i++) cin >> C[i];
    int mn = *min_element(C+1, C+10);
    while(N >= mn){
        int mx = N / mn;
        for(int i=9;i>=1;i--){
            if(N < C[i]) continue;
            if(1+(N-C[i])/mn >= mx){
                cout << i;
                N -= C[i];
                break;
            }
        }
    }
}   