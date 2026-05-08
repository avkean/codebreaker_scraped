#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define ll long long

int bin[100000][17];
vector<vector<int>>adj(100000);
void dfs(int x, int par){
    for(int node:adj[x]){
        if(node!=par){
            bin[node][0]=x;
            dfs(node, x);
        }
    }
}

//-1 : no ancestor
//-1e9: null

ll dp(int idx, int pwr){
    if(idx<0)return -1;
    if(bin[idx][pwr]>=-1) return bin[idx][pwr];
    ll last=dp(idx, pwr-1);
    if (last==-1) return bin[idx][pwr]=-1;
    return bin[idx][pwr]=dp(last, pwr-1);
}
int main(){
    int n;cin>>n;
    for(int j=0;j<=16;j++)bin[0][j]=-1;
    for(int i=1;i<n;i++){
        for(int j=0;j<=16;j++)bin[i][j]=-1e9;
        int a,b;cin>>a>>b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    dfs(0, 0);
    for(int i=1;i<=16;i++){
        for(int j=0;j<n;j++){
            if(bin[j][i]==-1e9) dp(j, i);
        }
    }
    int q;cin>>q;
    while(q--){
        int x,k;cin>>x>>k;
        for(int i=16;i>=0;i--){
            if(k==0)break;
            // cout<<((k>>i)&1)<<" ";
            if((k>>i)&1) x=bin[x][i];
            if(x==-1)break;
        }
        if(x<0)x=-1;
        cout<<x<<endl;
    }
}