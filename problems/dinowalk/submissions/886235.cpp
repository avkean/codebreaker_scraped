#include <bits/stdc++.h>
using namespace std;

int n,h,f;
vector<pair<int,int>> adj[505];
vector<pair<int,int>> adj_r[505];

bool bfs(vector<pair<int,int>> a[],int from,int x){
    bool vis[505];
    memset(vis,0,sizeof(vis));
    queue<int> q;
    q.push(from);
    vis[from]=1;
    while(!q.empty()){
        f=q.front();
        q.pop();
        for(auto[u,h] : a[f]){
            if(h>=x && !vis[u]){
                vis[u]=1;
                q.push(u);
            }
        }
    }
    
    for(int i=0;i<n;++i){
        if(!vis[i]){
            return false;
        }
    }
    return true;
}

bool can(int x){
    return bfs(adj,0,x) && bfs(adj_r,0,x);
}

int main(){
    cin>>n;
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            cin>>h;
            if(h>0){
                adj[i].push_back({j,h});
                adj_r[j].push_back({i,h});
            }
        }
    }

    int low=0,high=1e6,ans=0;
    while(low<=high){
        int mid=(low+high)/2;
        if(can(mid)){
            ans=mid;
            low=mid+1;
        }else{
            high=mid-1;
        }
    }
    cout<<ans;
}