#include <bits/stdc++.h>
using namespace std;
const int N = 3e5 + 5;
int n, ans, dp[N], dpr[N], mxd[N];
vector<int> adj[N];

void dfs1(int u, int p){
    for(auto v : adj[u]) if(v != p) dfs1(v, u), dp[u] = max(dp[u], dp[v] + 1);
}

void dfs(int u, int p){
    pair<int, int> mx, smx;
    for(auto v : adj[u]){
        if(v != p){
            if(dp[v] + 1 > mx.first){
                smx = mx;
                mx = {dp[v] + 1, v};
            }else if(dp[v] + 1 > smx.first){
                smx = {dp[v] + 1, v};
            }
        }
    }
    mxd[u] = mx.first + smx.first;
    for(auto v : adj[u]){
        if(v != p){
            dpr[v] = dpr[u] + 1;
            if(v != mx.second) dpr[v] = max(dpr[v], mx.first + 1);
            else dpr[v] = max(dpr[v], smx.first + 1);
            dfs(v, u);
            mxd[u] = max(mxd[u], mxd[v]);
        }
    }
}

void dfs2(int u, int p){
    pair<int, int> mx = {dpr[u], 0}, smx, tmx;
    for(auto v : adj[u]){
        if(v != p){
            if(dp[v] + 1 > mx.first){
                tmx = smx;
                smx = mx;
                mx = {dp[v] + 1, v};
            }else if(dp[v] + 1 > smx.first){
                tmx = smx;
                smx = {dp[v] + 1, v};
            }else if(dp[v] + 1 > tmx.first){
                tmx = {dp[v] + 1, v};
            }
        }
    }
    for(auto v : adj[u]){
        if(v != p){
            if(v == mx.second) ans = max(ans, mxd[v] + 1 + smx.first + tmx.first);
            else if(v == smx.second) ans = max(ans, mxd[v] + 1 + mx.first + tmx.first);
            else ans = max(ans, mxd[v] + 1 + mx.first + smx.first);
            dfs2(v, u);
        }
    }
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;
    for(int i = 1;i<n;i++){
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs1(1, -1);
    dfs(1, -1);
    dfs2(1, -1);
    cout << ans;
}