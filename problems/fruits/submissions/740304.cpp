#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 200 + 5;
const int INF = 1e18;
const int beeg = 1e9;
bool dbg = true;
main(){
    int N, K;
    cin >> N >> K;
    int G[N], E[N];
    for(int i=0;i<N;i++) cin >> G[i];
    for(int i=0;i<N;i++) cin >> E[i];
    int cur = 0;
    int ans = 0;
    for(int i=0;i<N;i++){
        if(cur < i-K) cur++;
        while(cur <= i){
            if(G[cur] <= E[i]){
                E[i] -= G[cur];
                ans += G[cur];
                cur++;
            }
            else{
                G[cur] -= E[i];
                ans += E[i];
                break;
            }
        }
    }
    cout << ans;
}   