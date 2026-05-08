#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define pii pair <int,int> 
const int N=3e5+5;
const int INF=1e18;

int n,m,w[N],p[N],d1[N],dn[N],id,low[N],num[N],tin[N],tout[N],ans;
vector <pii> adj[N],g[N];
bool mark[N];

void dijkstra(int s,int d[]){
    priority_queue <pii,vector <pii>,greater <pii>> pq;
    pq.push({d[s]=0,s});
    while(!pq.empty()){
        auto [d_u,u]=pq.top();
        pq.pop();
        for(auto [v,idx]:adj[u]) if(d_u+w[idx]<d[v]) pq.push({d[v]=d_u+w[idx],v});
    }
}

bool dfs(int u,int p_id,int mid){
    num[u]=low[u]=++id;
    tin[u]=id;
    for(auto [v,i]:g[u]){
        if(i==p_id) continue;
        if(!num[v]){
            if(dfs(v,i,mid)) return true;
            low[u]=min(low[u],low[v]);
            if(low[v]==num[v] && tin[v]<=tin[n] && tout[n]<=tout[v]){
                if(d1[u]+w[i]+p[i]+dn[v]>mid && d1[v]+w[i]+p[i]+dn[u]>mid){
                    return true;
                }
            }
        }
        else low[u]=min(low[u],num[v]);
    }
    tout[u]=id;
    return false;
}

bool check(int mid){
    for(int i=1;i<=n;i++){
        g[i].clear();
        low[i]=num[i]=0;
        tin[i]=tout[i]=0;
    }
    for(int i=1;i<=m;i++) mark[i]=false;
    for(int u=1;u<=n;u++){
        for(auto [v,i]:adj[u]){
            if(!mark[i] && (d1[u]+w[i]+dn[v]<=mid || d1[v]+w[i]+dn[u]<=mid)){
                mark[i]=true;
                g[u].push_back({v,i});
                g[v].push_back({u,i});
            }
        }
    }
    id=0;
    return dfs(1,-1,mid);
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin >> u >> v >> w[i];
        adj[u].push_back({v,i});
        adj[v].push_back({u,i});
    }
    for(int i=m;i>=1;i--) p[i]=max(p[i+1],w[i+1]);
    for(int i=0;i<N;i++) d1[i]=dn[i]=INF;
    dijkstra(1,d1);
    dijkstra(n,dn);
    int l=d1[n],r=d1[n]+p[1];
    ans=d1[n]-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(check(mid)){
            ans=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    cout << ans+1;
}