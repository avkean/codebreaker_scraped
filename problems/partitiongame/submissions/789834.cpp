#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 35005;
const ll maxk = 105;

ll N,K,a[maxn];

deque<ll> pos[maxn];
ll curl=0,curr=-1,cost=0;
void rgset(ll l,ll r){
    while(curr<r){
        curr++;
        if(!pos[a[curr]].empty()) cost -= pos[a[curr]].back()-pos[a[curr]][0];
        pos[a[curr]].push_back(curr);
        cost += pos[a[curr]].back()-pos[a[curr]][0];
    }
    while(l<curl){
        curl--;
        if(!pos[a[curl]].empty()) cost -= pos[a[curl]].back()-pos[a[curl]][0];
        pos[a[curl]].push_front(curl);
        cost += pos[a[curl]].back()-pos[a[curl]][0];
    }
    while(r<curr){
        cost -= pos[a[curr]].back()-pos[a[curr]][0];
        pos[a[curr]].pop_back();
        if(!pos[a[curr]].empty()) cost += pos[a[curr]].back()-pos[a[curr]][0];
        curr--;

    }
    while(curl<l){
        cost -= pos[a[curl]].back()-pos[a[curl]][0];
        pos[a[curl]].pop_front();
        if(!pos[a[curl]].empty()) cost += pos[a[curl]].back()-pos[a[curl]][0];
        curl++;
    }
} 

ll dp[maxk][maxn];
void dnc(ll l,ll r,ll lay,ll optl,ll optr){
    if(r<l) return;
    ll mid = l+r>>1;
    ll opt = -1;

    for(int i=max(0ll,optl);i<=min(mid-1,optr);i++){
        rgset(i+1,mid);
        if(dp[lay-1][i]==LLONG_MAX) continue;
        if(dp[lay-1][i]+cost<=dp[lay][mid]){
            dp[lay][mid] = dp[lay-1][i]+cost;
            opt = i;
        }
    }
    dnc(l,mid-1,lay,optl,opt);
    dnc(mid+1,r,lay,opt,optr);
}

void solve(){
    cin >> N >> K;
    for(int i=0;i<N;i++) cin >> a[i];
    for(int i=0;i<N;i++){
        rgset(0,i);
        dp[1][i] = cost;
    }
    
    for(int lay=2;lay<=K;lay++){
        fill(dp[lay],dp[lay]+N,LLONG_MAX);
        dnc(0,N-1,lay,0,N-1);
        /*for(int i=0;i<N;i++){
            dp[lay][i] = LLONG_MAX;
            for(int j=0;j<i;j++){
                rgset(j+1,i);
                if(dp[lay-1][j]==LLONG_MAX) continue;
                dp[lay][i] = min(dp[lay][i],dp[lay-1][j]+cost);
            }
        }*/
    }
    cout << dp[K][N-1] << '\n';
}


int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    ll t=1;
    while(t--){
        solve();
    }
}