#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int m,n,s; cin >> m >> n >> s;
    vector<vector<int>> dist(m,vector<int>(n,-1));
    queue<pair<int,int>> q;
    for (int i=0;i<s;i++){
        int r,c;
        cin >> r >> c;
        r--, c--;
        dist[r][c]=0;
        q.push({r,c});
    }
    int dr[8] = {-1,-1,-1,0,0,1,1,1};
    int dc[8] = {-1,0,1,-1,1,-1,0,1};
    while (!q.empty()) {
        auto [r,c]=q.front(); q.pop();
        for (int i=0;i<8;i++){
            int nr=r+dr[i];
            int nc=c+dc[i];
            if (nr >= 0 and nr < m and nc >= 0 and nc < n and dist[nr][nc] == -1){
                dist[nr][nc]=dist[r][c]+1;
                q.push({nr,nc});
            }
        }
    }
    int max_dist=0;
    for (int i=0;i<m;i++) for (int j=0;j<n;j++) max_dist=max(max_dist,dist[i][j]);
    cout << max_dist+1;
}