#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 105;
const ll maxk = 10;

ll N,T;
vector<ll> sub[maxn];
vector<pair<ll,ll>> algo[maxn];

ll dp[maxn][1<<maxk];
ll dp2[maxn*100],dp3[maxn*100];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> T;
    for(int i=0;i<N;i++){
        ll k;cin >> k;
        while(k--){
            ll v;cin >> v;
            sub[i].push_back(v);
        }
    }
    for(int i=0;i<N;i++){
        ll m;cin >> m;
        for(int j=0;j<m;j++){
            ll l,c;cin >> l >> c;
            ll tmp = 0;
            while(l--){
                ll v;cin >> v;
                tmp |= (1ll<<v);
            }
            algo[i].push_back({c,tmp});
        }
    }

    memset(dp,-1,sizeof(dp));
    for(int i=0;i<N;i++){
        dp[i][0] = 0;
        for(auto& tmp:algo[i]){
            ll cst = tmp.first;
            ll mask = tmp.second;
            for(int mask2=0;mask2<(1ll<<sub[i].size());mask2++){
                if(dp[i][mask2]==-1) continue;
                if(dp[i][mask2|mask]==-1) dp[i][mask2|mask] = dp[i][mask2]+cst;
                else dp[i][mask2|mask] = min(dp[i][mask2|mask],dp[i][mask2]+cst);
            }
        }
    }

    memset(dp2,-1,sizeof(dp2));
    dp2[0] = 0;
    for(int i=0;i<N;i++){
        memset(dp3,-1,sizeof(dp3));
        dp3[0] = 0;
        for(int mask=0;mask<(1ll<<sub[i].size());mask++) if(dp[i][mask]!=-1){
            ll score = 0;
            for(int j=0;j<sub[i].size();j++) if(mask&(1ll<<j)) score += sub[i][j];
            for(int j=N*100;j>=0;j--) if(dp2[j]!=-1){
                if(j+score<=N*100){
                    if(dp3[j+score]==-1) dp3[j+score] = dp2[j]+dp[i][mask];
                    else dp3[j+score] = min(dp3[j+score],dp2[j]+dp[i][mask]);
                } 
            }
        }
        for(int j=N*100;j>=0;j--) dp2[j] = dp3[j];
    }
    for(int j=N*100;j>=0;j--){
        if(dp2[j]==-1) continue;
        if(dp2[j]>T) continue;
        cout << j << '\n';
        return 0;
    }
}