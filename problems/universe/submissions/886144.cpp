#include <bits/stdc++.h>
using namespace std;

int n,k,ans=0;
vector<int> a;
vector<vector<int>> adj;

void dfs(int u,int parent,int cats){
    if (a[u]) cats++;
    else cats=0;
    if (cats>k) return;
    bool isLeaf=true;
    for (int v:adj[u]){
        if (v==parent) continue;
        isLeaf=false;
        dfs(v,u,cats);
    }
    if (isLeaf) ans++;
}

int main() {
    cin >> n >> k;
    a.resize(n+1);
    adj.resize(n+1);
    for (int i=1;i<=n;i++) cin >> a[i];
    for (int i=0;i<n-1;i++){
        int x,y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    dfs(1,0,0);
    cout << ans;
}