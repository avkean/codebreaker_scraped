#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;

ll N,K,a[maxn];
vector<ll> adj[maxn];
ll dp1[maxn],dp2[maxn];
ll c1[maxn],cur2[maxn];

void dfs(ll x,ll p){
    dp1[x] = dp2[x] = a[x];
    for(ll child:adj[x]) if(child!=p){
        dfs(child,x);
        dp1[x] += max(0ll,dp1[child]-K);
    }

    c1[x] = -1;cur2[x] = 0;
    ll cur = a[x];
    for(ll child:adj[x]) if(child!=p) cur += max(0ll,dp1[child]-K);
    for(ll child:adj[x]) if(child!=p){
        cur -= max(0ll,dp1[child]-K);
        cur += dp2[child];
        if(dp2[x]<cur){
            cur2[x] = max(cur2[x],dp2[x]);
            dp2[x] = cur;
            c1[x] = child;
        }
        else{
            cur2[x] = max(cur2[x],cur);
        }
        cur -= dp2[child];
        cur += max(0ll,dp1[child]-K);
    }
}

ll check1[maxn],check2[maxn];
ll ans = 0;
void dfs2(ll x,ll p){
    dp1[x] = dp2[x] = a[x];
    for(ll child:adj[x]) dp1[x] += max(0ll,dp1[child]-K);
    c1[x] = -1;cur2[x] = a[x];
    ll cur = a[x];
    for(ll child:adj[x]) cur += max(0ll,dp1[child]-K);
    for(ll child:adj[x]){
        cur -= max(0ll,dp1[child]-K);
        cur += dp2[child];
        if(dp2[x]<cur){
            cur2[x] = max(cur2[x],dp2[x]);
            dp2[x] = cur;
            c1[x] = child;
        }
        else{
            cur2[x] = max(cur2[x],cur);
        }
        cur -= dp2[child];
        cur += max(0ll,dp1[child]-K);
    }
    
    //assert(dp1[x]==check1[x]);
    //assert(dp2[x]==check2[x]);
    ans = max(ans,dp2[x]);
    for(ll child:adj[x]) if(child!=p){
        ll tmp = max(0ll,dp1[child]-K),tmp2=0;
        dp1[x] -= tmp;
        tmp2 = dp2[x];
        if(child==c1[x]) dp2[x] = cur2[x]-max(0ll,dp1[child]-K);
        else dp2[x] = dp2[x]-max(0ll,dp1[child]-K);

        dfs2(child,x);
        dp1[x] += tmp;
        dp2[x] = tmp2;
    }
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> K;
    for(int i=1;i<=N;i++) cin >> a[i];
    for(int i=1;i<N;i++){
        ll u,v;cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1,-1);
    dfs2(1,-1);
    cout << ans << '\n';
}