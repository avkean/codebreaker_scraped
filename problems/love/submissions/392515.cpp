#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000
#define MOD 1000000007

int n, k, x, f[5][5], ans[100000][32];
vector<int> adj[100000];
vector<pair<int, int>> avail[5];

void dfs(int x, int p) {
    for(int i : adj[x]) if(i != p) dfs(i, x);
    for(int i = 0; i < k; i++) {
        int tmp[1<<k];
        memset(tmp, 0, sizeof(tmp));
        tmp[0] = 1;
        bool f = true;
        for(int it : adj[x]) if(it != p) {
            if(f) {
                for(int j = 0; j < 1<<k; j++) tmp[j] = ans[it][j];
                f = false;
            } else {
                int tmp2[1<<k];
                memset(tmp2, 0, sizeof(tmp2));
                for(auto j : avail[i]) {
                    tmp2[j.first|j.second] += tmp[j.first]*ans[it][j.second];
                    tmp2[j.first|j.second] %= MOD;
                }
                for(int j = 0; j < 1<<k; j++) tmp[j] = tmp2[j];
            }
        }
        for(int j = 0; j < 1<<k; j++) {
            ans[x][j|(1<<i)] += tmp[j];
            ans[x][j|(1<<i)] %= MOD;
        }
    }
}


int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int t;
    cin >> t;
    while(t--) {
        cin >> n >> k;
        for(int i = 0; i < n; i++) adj[i].clear();
        for(int i = 0; i < k; i++) avail[i].clear();
        for(int i = 0; i < n; i++) for(int j = 0; j < 1<<k; j++) ans[i][j] = 0;
        for(int i = 0; i < k; i++) for(int j = 0; j < k; j++) {
            cin >> f[i][j];
            f[i][j]--;
        }
        for(int i = 1; i < n; i++) {
            cin >> x;
            x--;
            adj[x].push_back(i);
            adj[i].push_back(x);
        }
        for(int i = 0; i < 1<<k; i++) {
            for(int j = 0; j < 1<<k; j++) {
                int cur = 0;
                for(int l = 0; l < k; l++) if(i &(1<<l)) {
                    for(int m = 0; m < k; m++) if(j&(1<<m)) {
                        cur |= (1<<f[m][l])|(1<<f[l][m]);
                    }
                }
                if(__builtin_popcountll(cur) == 1) avail[__builtin_ctzll(cur)].push_back({i, j});
            }
        }
        dfs(0, -1);
        int sm = 0;
        for(int i = 0; i < 1<<k; i++) sm += ans[0][i];
        cout << sm%MOD << '\n';
    }
}
