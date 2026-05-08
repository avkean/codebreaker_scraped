#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000
#define MOD 998244353

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, k, l;
    cin >> n >> k >> l;
    int a[k], b[l], cnt[n+1];
    vector<int> v;
    memset(cnt, 0, sizeof(cnt));
    for(int i = 0; i < k; i++) {
        cin >> a[i]; a[i]--;
        cnt[a[i]]++;
        cnt[a[i]+1]++;
    }
    for(int i = 0; i < l; i++) cin >> b[i];
    for(int i = 0; i <= n; i++) if(cnt[i]%2) v.push_back(i);
    k = v.size();
    if(k % 2 == 1) {
        cout << -1 << '\n';
        return 0;
    }
    vector<int> adj[n+1];
    for(int i = 0; i <= n; i++) {
        for(int j = 0; j < l; j++) if(i+b[j] <= n) {
            adj[i].push_back(i+b[j]);
            adj[i+b[j]].push_back(i);
        }
    }
    int dist[k][n+1];
    memset(dist, -1, sizeof(dist));
    for(int i = 0; i < k; i++) {
        queue<int> q;
        q.push(v[i]);
        dist[i][v[i]] = 0;
        while(!q.empty()) {
            int c = q.front();
            q.pop();
            for(int j : adj[c]) if(dist[i][j] == -1) {
                dist[i][j] = dist[i][c]+1;
                q.push(j);
            }
        }
    }
    int dp[1<<k]; dp[0] = 0;
    for(int i = 1; i < 1<<k; i++) if(__builtin_popcountll(i)%2 == 0) {
        vector<int> v2;
        for(int j = 0; j < k; j++) if(i&(1<<j)) {
            v2.push_back(j);
        }
        dp[i] = INF;
        for(int j : v2) if(dist[v2[0]][v[j]] != -1) dp[i] = min(dp[i], dp[i^(1<<v2[0])^(1<<j)]+dist[v2[0]][v[j]]);
    }
    cout << (dp[(1<<k)-1]<INF?dp[(1<<k)-1]:-1) << '\n';
}
