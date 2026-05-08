#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,s;

vector<int> adj[1000001];
int dis[1000001];
bool vis[1000001];

void bfs(int start){
    queue<int> q; 
    q.push(start);
    vis[start]=1; dis[start]=0;

    while(!q.empty()){
        int cur=q.front(); q.pop();
        for(int i=1;i<=min(6ll,n-cur);i++){
            int next=cur+i; 
            if(!vis[next]){
                while(!adj[next].empty() && !vis[next]){
                    dis[next]=dis[cur]+1;
                    vis[next]=1;
                    next=adj[next][0];
                }
                if(!vis[next]){
                    q.push(next);
                    vis[next]=1; dis[next]=dis[cur]+1;
                }
            }
        }
    }
}

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n>>s; int a,b;
    for(int i=0;i<s;i++){
        cin>>a>>b;
        adj[a].push_back(b);
    }
    memset(dis,-1,sizeof(dis));
    bfs(1);

    if(dis[n]!=-1) cout<<dis[n];
    else cout<<-1;
}