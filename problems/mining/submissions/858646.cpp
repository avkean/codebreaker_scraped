#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int nx = 305;
const int kx = 132+1;
const int INF = 1e9;
int a[nx][nx];
string g[nx];
int h, w, k, sx, sy, ex, ey, ans = INF;
int dr[] = {0, 0, 1, -1};
int dc[] = {1, -1, 0, 0};
vector<vector<vector<int>>> dp(nx, vector<vector<int>>(nx, vector<int>(kx, INF)));

void bfs(int r, int c, int start_k){
    queue<tuple<int, int, int>> q;
    q.push({r, c, start_k});
    dp[r][c][start_k] = 0;

    while(!q.empty()){
        auto [y, x, curr] = q.front();
        q.pop();

        for(int i=0;i<4;i++) {
            int nr = y+dr[i];
            int nc = x+dc[i];

            if(nr<1 || nr>h || nc<1 || nc>w || a[nr][nc]==2) continue;

            int nxt = curr;
            if(a[nr][nc] == 1) nxt--;

            if(nxt >= 0 && dp[nr][nc][nxt] == INF) {
                dp[nr][nc][nxt] = dp[y][x][curr] + 1;
                q.push({nr, nc, nxt});
            }
        }
    }
}

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>h>>w>>k;
    for(int i=1;i<=h;i++) cin>>g[i];
    for(int i=1;i<=h;i++){
        for(int j=1;j<=w;j++){
            if(g[i][j-1]=='S'){
                sx = j;
                sy = i;
                a[i][j] = 0;
            }
            else if(g[i][j-1]=='E'){
                ex = j;
                ey = i;
                a[i][j] = 0;
            }
            else if(g[i][j-1]=='.') a[i][j] = 0;
            else if(g[i][j-1]=='W') a[i][j] = 1;
            else if(g[i][j-1]=='B') a[i][j] = 2;
        }
    }
    bfs(sy, sx, k);
    for(int i=0;i<=k;i++){
        ans = min(ans, dp[ey][ex][i]);
    }
    if(ans==INF) cout<<-1;
    else cout<<ans;
}