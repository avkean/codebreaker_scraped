#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 55;
struct Flowedge{
    ll v,cap,flow,rid;
};
struct FlowGraph{
    ll N;
    vector<ll> dis,ptr;
    vector<vector<Flowedge>> adj;
    FlowGraph(ll n){
        N = n;
        adj.resize(n);
    }
    void addEdge(ll u,ll v,ll cap){
        ll id = adj[u].size(),rid = adj[v].size();
        adj[u].push_back(Flowedge({v,cap,0,rid}));
        adj[v].push_back(Flowedge({u,0,0,id}));
    }
    queue<ll> q;
    bool bfs(ll s,ll t){
        dis.assign(N,-1);
        while(!q.empty()) q.pop();
        dis[s] = 0;
        q.push(s);
        while(!q.empty()){
            ll cur = q.front();
            q.pop();
            for(Flowedge e:adj[cur]){
                if(e.cap==e.flow) continue;
                if(dis[e.v]!=-1) continue;
                dis[e.v] = dis[cur]+1;
                q.push(e.v);
            }
        }
        return dis[t]!=-1;
    }
    ll dfs(ll u,ll t,ll flow){
        if(u==t) return flow;
        for(;ptr[u]<adj[u].size();ptr[u]++){
            Flowedge &e = adj[u][ptr[u]];
            if(dis[u]+1!=dis[e.v]) continue;
            if(e.cap==e.flow) continue;
            ll cflow = min(flow,e.cap-e.flow);
            cflow = dfs(e.v,t,cflow);
            if(cflow>0){
                e.flow += cflow;
                adj[e.v][e.rid].flow -= cflow;
                return cflow;
            }
        }
        return 0;
    }
    ll flow(ll s,ll t){
        ll res = 0;
        while(bfs(s,t)){
            ptr.assign(N,0);
            ll cflow = dfs(s,t,LLONG_MAX);
            while(cflow>0){
                res += cflow;
                cflow = dfs(s,t,LLONG_MAX);
            }
        }
        return res;
    }
};
FlowGraph fg(3*maxn*maxn+5);

ll N,M;
char grid[maxn][maxn];

int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M;
    for(int i=1;i<=N;i++) for(int j=1;j<=M;j++) cin >> grid[i][j];

    ll cnt = N*M+1;
    for(int i=1;i<=N;i++){
        for(int l=1;l<=M;l++){
            if(grid[i][l]=='.') continue;
            int r = l;
            fg.addEdge(0,cnt,1);
            while(r<=M && grid[i][r]=='x'){
                fg.addEdge(cnt,(i-1)*M+r,LLONG_MAX);
                r++;
            }
            cnt++;
            l = r-1;
        }
    }
    for(int j=1;j<=M;j++){
        for(int l=1;l<=N;l++){
            if(grid[l][j]=='.') continue;
            int r = l;
            fg.addEdge(cnt,3*maxn*maxn+3,1);
            while(r<=N && grid[r][j]=='x'){
                fg.addEdge((r-1)*M+j,cnt,LLONG_MAX);
                r++;
            }
            cnt++;
            l = r-1;
        }
    }
    cout << fg.flow(0,3*maxn*maxn+3) << '\n';

}