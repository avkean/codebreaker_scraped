#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 2e5+5;

ll N,a[maxn];
vector<ll> adj[maxn];
ll indeg[maxn];
bool vis[maxn];

queue<ll> blackpink[3];
ll solve(ll st){
    memset(vis,0,sizeof(vis));
    while(!blackpink[1].empty()) blackpink[1].pop();
    while(!blackpink[2].empty()) blackpink[2].pop();

    for(int i=1;i<=N;i++){
        indeg[i] = adj[i].size();
        if(indeg[i]==1){
            blackpink[(a[i]==0 ? st:a[i])].push(i);
        }
    }

    ll ans = 0;
    for(;!blackpink[1].empty() || !blackpink[2].empty();st^=0b11,ans++){
        while(!blackpink[st].empty()){
            ll cur = blackpink[st].front();
            blackpink[st].pop();

            if(vis[cur]) continue;
            vis[cur] = true;
            for(ll nei:adj[cur]) if(!vis[nei]){
                indeg[nei]--;
                if(indeg[nei]==1){
                    blackpink[(a[nei]==0 ? st:a[nei])].push(nei);
                }
            }
        }
    }
    return ans;
}

int main(){
    scanf("%lld",&N);
    for(int i=1;i<=N;i++) scanf("%lld",&a[i]);
    for(int i=1;i<N;i++){
        ll u,v;scanf("%lld%lld",&u,&v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    printf("%lld\n",min(solve(1),solve(2)));
}