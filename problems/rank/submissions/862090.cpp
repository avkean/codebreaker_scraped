#include <bits/stdc++.h> 
using namespace std; 
const int maxn = 1000; 
int n, m, vis[maxn + 5]; 
bool ok = true; 
vector<int> ans, adj[maxn + 5]; 

void dfs(int x){ 
    vis[x] = 1; 
    if(!ok){ 
        return; 
    }
    for(int i : adj[x]){ 
        if(vis[i] == 0){ 
            dfs(i); 
        } else if(vis[i] == 1){ 
            ok = false; 
            return; 
        }
    } 

    vis[x] = 2; 
    ans.push_back(x); 
    return; 
}
signed main(){ 
    ios_base::sync_with_stdio(false); 
    cin.tie(0); 
    cout.tie(0); 

    cin >> n >> m; 
    for(int i = 1; i <= m; ++i){ 
        string s; 
        cin >> s;
        int x = s.find('>'), y = s.find(','); 
        s.replace(x, 1, " "); 
        s.replace(y, 1, " "); 
        stringstream ss(s); 
        if(x < y){ 
            int u, v1, v2; 
            ss >> u >> v1 >> v2; 
            adj[u].push_back(v1); 
            adj[u].push_back(v2); 
        } else { 
            int u1, u2, v; 
            ss >> u1 >> u2 >> v; 
            adj[u1].push_back(v); 
            adj[u2].push_back(v); 
        }
    } 

    for(int i = 1; i <= n; ++i){ 
        if(vis[i] == 0){ 
            dfs(i); 
        }
    } 

    if(ok){ 
        reverse(ans.begin(), ans.end()); 
        for(int i : ans){ 
            cout << i << ' '; 
        } 
        return 0; 
    } else { 
        cout << 0 << '\n'; 
        return 0; 
    }
}