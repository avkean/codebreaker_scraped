#include <bits/stdc++.h>
#include "basma.h"
using namespace std;

int nxt[31];
bool vis[31];
int cycle = 1, endp = -1;
void cycle_dfs(int x){
    vis[x] = true;
    if (!vis[nxt[x]]){
        cycle++;
        cycle_dfs(nxt[x]);
    }
    else{
        endp = nxt[x];
        return;
    }
}

vector<bool> receive_message(vector<vector<bool>> R){
    int dist_bits[31];
    for (int i=0; i<31; i++){
        for (int j=0; j<16; j++){
            if (R[j][i] == 1){
                nxt[i] = (i+j+1)%31;
                dist_bits[i] = j+1;
                break;
            }
        }
    }

    unordered_map<int, bool> not_cont;
    for (int i=0; i<31; i++){
        cycle = 1, endp = -1;
        memset(vis, false, sizeof(vis));

        cycle_dfs(i);
        if (endp != i) continue;

        if (cycle == 16){
            memset(vis, false, sizeof(vis));
            int cur = i;
            not_cont[cur] = true;
            for (int j=0; j<15; j++){
                cur = nxt[cur];
                not_cont[cur] = true;
            }

            break;
        }
    }

    for (int i=0; i<31; i++){
        if (!not_cont[i]) dist_bits[i] = 0;
    }

    vector<bool> ans;
    for (int i=0; i<66; i++){
        for (int j=0; j<31; j++){
            if (!not_cont[j]) continue;
            if (dist_bits[j] == 0) ans.push_back(R[i][j]);
            else dist_bits[j]--;
        }
    }
    
    // cout << ans.size() << "\n";
    // for (auto it : ans) cout << it;
    assert(ans.size() == 1025);
    reverse(ans.begin(), ans.end());
    bool seen = false;
    while (!seen){
        bool lst = ans.back();
        ans.pop_back();
        if (lst == 1) seen = true;
    }
    reverse(ans.begin(), ans.end());

    return ans;
}