#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 100001;

ll N;
vector<ll> adj[maxn],radj[maxn];
priority_queue<array<ll,2>> pq;
bool processed[maxn];
ll depth[maxn];

void dfs(ll x){
    for(ll c:adj[x]) if(depth[c]==0){
        depth[c] = depth[x]+1;
        dfs(c);
    }
}
void dfs2(ll x){
    for(ll c:adj[x]) if(depth[c] > depth[x]){
        printf("%lld %lld\n",x,c);
        dfs2(c);
    }
}

int main(){
    scanf("%lld",&N);
    for(int i=1;i<N;i++){
        ll u,v;scanf("%lld%lld",&u,&v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    depth[1] = 1;
    dfs(1);
    //for(int i=0;i<N;i++) cerr << depth[i] << ' ';
    //cerr << '\n';

    
    ll M;scanf("%lld",&M);while(M--){
        ll H;scanf("%lld",&H);
        pq.push({depth[H],H});
        processed[H] = true;
        printf("%lld %lld\n",0,H);
    }
    while(!pq.empty()){
        ll cur = pq.top()[1];
        pq.pop();
        if(cur==1) continue;
        for(ll par:adj[cur]) if(depth[par] < depth[cur]){
            printf("%lld %lld\n",cur,par);
            if(!processed[par]) pq.push({depth[par],par});
            processed[par] = true;
        }
    }
    dfs2(1);
}