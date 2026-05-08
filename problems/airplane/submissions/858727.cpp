#include<bits/stdc++.h>
using namespace std;

#define ll long long
const ll maxn = 2e5 + 5;
ll a[maxn];
vector<ll> adj[maxn];
ll n,m;
ll vis[maxn];
vector<ll> distart (maxn);
vector<ll> disend (maxn);


void dijkstra(ll s, vector<ll>& dis){
    dis.resize(n+1);
    fill(dis.begin(),dis.end(),1e18);
    fill(vis,vis + maxn,0);
    dis[s] = 0;
    priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>> pq;
    pq.push({dis[s],s});
    while(!pq.empty()){
        ll u = pq.top().second;
        pq.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        for(auto v : adj[u]){
            if(dis[v] > max(a[v],dis[u] + 1)){
                dis[v] = max(a[v],dis[u] + 1);
                pq.push({dis[v],v});
            }
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    for(ll i = 1;i<=n;i++){
        cin >> a[i];
    }
    for(ll i = 1;i<=m;i++){
        ll u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dijkstra(1,distart);
    dijkstra(n,disend);
    ll ans = 1e9;
    for(ll u = 1;u<=n;u++){
        ans = min(ans,2*max(distart[u],disend[u]));
        for(auto v : adj[u]){
            ans = min(ans,2*max(distart[u],disend[v]) + 1);
            ans = min(ans,2*max(distart[v],disend[u])+1);
        }
    }
    cout << ans << endl;
    return 0;
}