#include "archaeologist.h"
#include <utility>
#include <vector>
using namespace std;

void dfs(int u, int p, vector<int> &dp, vector<vector<int>> &adj){
    if (u != 0 && adj[u].size() == 1){
        dp[u] = 1;
        return;
    }
    for (int v: adj[u]){
        if (v == p) continue;
        dfs(v, u, dp, adj);
        dp[u] += dp[v];
    }
}

void archaeologist(int N, int K, int L, std::vector<int> map, int lightlevel, std::vector<int> paths) {
    int n = N, k = K, l = L;
    // sub 1
    if (l == 1){
        for (int i = 0; i < paths.size(); i++){
            if (paths[i] != 1){
                // definitely still got leafs left, go here
                auto pa = take_path(i);
                set_light(1);
                break;
            }
        }
        return;
    }
    vector<int> dp(n+5, 0);
    vector<vector<int>> adj(n+5, vector<int>());
    for (int i = 1; i < n; i++){
        int u = i, v = map[i];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(0, -1, dp, adj);
    int curRoom = 0, light = lightlevel;
    // current light is basically how many leafs left that havent explored + 1 %leafcount
    vector<int> nxtPaths = paths;
    while(true){
        if (light == 0){
            set_light(min(dp[curRoom], l));
        }
        else{
            bool zero = false;
            // sum = avalible nodes
            int sum = 0, nonzero = 0;
            for (int i = 0; i < nxtPaths.size(); i++){
                if (nxtPaths[i] == 0){
                    zero = true;
                }
                else{
                    sum += nxtPaths[i] - 1;
                    nonzero++;
                }
            }
            // preliminary reading
            if (zero){
                set_light(min(dp[curRoom] - nonzero, l));
            }
            else{
                set_light(min(sum, l));
            }
        }

        int chosen = -1;

        for (int i = 0; i < nxtPaths.size(); i++){
            if (nxtPaths[i] == 0){
                chosen = i;
                break;
            }
        }

        if (chosen == -1){
            for (int i = 0; i < nxtPaths.size(); i++){
                if (nxtPaths[i] != 1){
                    chosen = i;
                    break;
                }
            }
        }

        if (chosen == -1){
            break;
        }

        auto pa = take_path(chosen);
        light = nxtPaths[chosen];
        curRoom = pa.first;
        nxtPaths = pa.second;
    }
}