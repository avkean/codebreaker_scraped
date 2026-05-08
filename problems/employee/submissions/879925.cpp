#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define ll long long

int mx = 0;
vector<vector<int>>adj;
void dfs(int node, int level){
    if(adj[node].size()==0){
        mx = max(mx, level);
        return;
    }
    for(int i:adj[node]){
        dfs(i, level+1);
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;cin>>n;
    adj.resize(n+1);
    for(int i=1;i<n;i++){
        int p;cin>>p;
        adj[p].pb(i);
    }
    dfs(0, 1);
    cout<<mx;
}