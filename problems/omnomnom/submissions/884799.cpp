#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define fi first
#define se second

int memo[100005][2];
vector<int> adj[100005];

int dp(int n,int u,int eat){
    if(memo[n][eat]!=-1) return memo[n][eat];
    if(n<0) return -1e9;
    int re=0;
    if(eat){
        re++;
        for(int i=0;i<adj[n].size();i++){
            if(adj[n][i]==u) continue;
            re+=dp(adj[n][i],n,0);
        }
    }
    else{
        for(int i=0;i<adj[n].size();i++){
            if(adj[n][i]==u) continue;
            re+=max(dp(adj[n][i],n,1),dp(adj[n][i],n,0));
        }
    }
    return memo[n][eat]=re;
}

int main(){
    int n;
    cin>>n;
    for(int i=0;i<n-1;i++){
        int a,b; cin>>a>>b;
        a--; b--;
        adj[b].push_back(a);
        adj[a].push_back(b);
    }
    for(int i=0;i<100005;i++){
        for(int j=0;j<2;j++){
            memo[i][j]=-1;
        }
    }
    cout<<max(dp(0,-1,1),dp(0,-1,0));
}   