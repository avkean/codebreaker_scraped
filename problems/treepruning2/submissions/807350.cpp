#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 4e5+5;

ll N,M,K;
vector<ll> adj[maxn];
ll deg[maxn],lay[maxn];
queue<ll> q;
vector<ll> seggs;

bool vis[maxn];
ll sz[maxn],cnt[maxn];
void dfs(ll x,ll p){
    sz[x] = 1;
    vis[x] = true;
    for(ll child:adj[x]) if(child!=p){
        dfs(child,x);
        sz[x] += sz[child];
    }
}
void dfs2(ll x,ll p){
    //cerr << x << ' ' << lay[x] << '\n';
    cnt[lay[x]]++;
    for(ll child:adj[x]) if(child!=p){
        dfs2(child,x);
    }
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M >> K;
    while(M--){
        ll u,v;cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++;deg[v]++;
    }

    for(int i=0;i<N;i++) if(deg[i]<=1){
        q.push(i);
    }
    for(int t=0;!q.empty();t++){
        for(int i=q.size();i>0;i--){
            ll cur = q.front();
            q.pop();
            lay[cur] = t;
            for(ll nei:adj[cur]) if(--deg[nei]==1) q.push(nei);
        }
    }

    for(int i=0;i<N;i++) if(!vis[i]){
        dfs(i,-1);
        fill(cnt,cnt+sz[i],0);
        dfs2(i,-1);
        for(int j=0;j<sz[i];j++) if(cnt[j]>0) seggs.push_back(cnt[j]);
    }

    sort(seggs.begin(),seggs.end());
    //for(int j:seggs) cout << j << '\n';

    if(K>seggs.size()) cout << "0\n";
    else{
        while(K--) seggs.pop_back();
        cout << accumulate(seggs.begin(),seggs.end(),0) << '\n';
    }
}