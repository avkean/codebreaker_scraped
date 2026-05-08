#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 2e4+5;

ll N;
ll w[maxn],d[maxn];
ll tot=0;

ll red(ll l,ll r){
    return (w[r]-w[l-1])*d[l];
}

ll dp[maxn][3];
ll gans = -1e18;

void dnc(ll lay,ll l,ll r,ll optl,ll optr){
    if(l>r) return;
    ll mid = l+r>>1;
    ll opt = -1;
    ll st = max(1ll,optl),ed=min(mid,optr);

    dp[mid][lay] = -1e18;
    if(st>ed) return;

    for(int i=st;i<=ed;i++){
        ll v = dp[i][lay-1]+(w[N]-w[mid-1])*(d[mid]-d[i]);
        if(dp[mid][lay]<v){
            dp[mid][lay] = v;
            opt = i;
        }
    }
    if(opt==-1) return;

    gans = max(gans,dp[mid][lay]);

    dnc(lay,l,mid-1,optl,opt);
    dnc(lay,mid+1,r,opt,optr);

}

int main(){
    scanf("%lld",&N);
    for(int i=1;i<=N;i++) scanf("%lld%lld",&w[i],&d[i]);

    reverse(w+1,w+N+1);
    reverse(d+1,d+N+1);
    for(int i=1;i<=N;i++){
        d[i] += d[i-1];
        tot += d[i]*w[i];
        w[i] += w[i-1];
    }

    for(int i=1;i<=N;i++) dp[i][1] = red(i,N);
    dnc(2,1,N,1,N);
    printf("%lld\n",tot-gans);
}