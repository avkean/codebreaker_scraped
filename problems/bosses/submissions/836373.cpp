#include <bits/stdc++.h>

using namespace std;

const int mxN =5000;

int n, curr=0;

vector<int> pot[mxN], adj[mxN];

bool vis[mxN], vis2[mxN];

queue<int> q;

int dfs(int u){
    vis2[u]=true;
    int res=1;
    for(int v: adj[u]){
        if(!vis2[v]){
            res += dfs(v);
        }
    }
    curr += res;
    return res;
}


int f(int root){
    for(int i=0;i<n;++i) {vis[i]=false; vis2[i]=false; adj[i].clear();}
    q.push(root);
    vis[root]=1;
    int nodes=1;
    while(q.size()){
        int u = q.front();
        q.pop();
        for(int v : pot[u]){
            if(!vis[v]){
                vis[v]=true;
                nodes++;
                adj[u].push_back(v);
                q.push(v);
            }
        }
    }
    curr=0;
    if(nodes != n) return INT_MAX;
    dfs(root);

    return curr;




}






void solve() {
    cin >> n;
    for(int i=0,k;i<n;++i){
        cin >> k;
        for(int j=0,a;j<k;++j){
            cin >> a;
            a--;
            pot[a].push_back(i);
        }
    }
    int ans=INT_MAX;

    for(int i=0;i<n;++i){
        ans = min(ans, f(i));
    }
    cout << ans;

}



int main() {

    ios_base::sync_with_stdio(0);

    cin.tie(0);
    solve();
    return 0;

}
