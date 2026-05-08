#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
typedef pair<int,int> pi;

const int MAXN = 2013;
const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};

int N, E;
char grid[MAXN][MAXN];
int db[MAXN][MAXN], df[MAXN][MAXN];
bool vis[MAXN][MAXN];
pi stb, stf;

bool check(int x, int y) {
    return x >= 1 && x <= N && y >= 1 && y <= E;
}

void bfsBeary() {
    memset(vis, false, sizeof(vis));
    queue<pi> q;
    q.push(stb);
    db[stb.fi][stb.se] = 0;
    vis[stb.fi][stb.se] = true;

    while(!q.empty()) {
        pi u = q.front(); q.pop();
        for(int i = 0; i < 4; i++) {
            int nx = u.fi + dx[i], ny = u.se + dy[i];
            if(!check(nx, ny) || vis[nx][ny] || grid[nx][ny] == '@') continue;
            db[nx][ny] = db[u.fi][u.se] + 2;
            vis[nx][ny] = true;
            q.push({nx, ny});
        }
    }
}

void bfsFire() {
    memset(vis, false, sizeof(vis));
    queue<pi> q;
    q.push(stf);
    df[stf.fi][stf.se] = 0;
    vis[stf.fi][stf.se] = true;

    while(!q.empty()) {
        pi u = q.front(); q.pop();
        for(int i = 0; i < 4; i++) {
            int nx = u.fi + dx[i], ny = u.se + dy[i];
            if(!check(nx, ny) || vis[nx][ny]) continue;
            df[nx][ny] = df[u.fi][u.se] + 1;
            vis[nx][ny] = true;
            q.push({nx, ny});
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> N >> E;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= E; j++) {
            cin >> grid[i][j];
            if(grid[i][j] == 'B') {
                stb = {i, j};
                grid[i][j] = '.';
            }
            if(grid[i][j] == 'F') {
                stf = {i, j};
                grid[i][j] = '.';
            }
            db[i][j] = df[i][j] = LLONG_MAX;
        }
    }

    bfsBeary();
    bfsFire();

    int ans = LLONG_MAX;

    // Check left & right edges
    for(int i = 1; i <= N; i++) {
        if(db[i][1] + 1 < df[i][1]) ans = min(ans, db[i][1]);
        if(db[i][E] + 1 < df[i][E]) ans = min(ans, db[i][E]);
    }
    // Check top & bottom edges
    for(int j = 1; j <= E; j++) {
        if(db[1][j] + 1 < df[1][j]) ans = min(ans, db[1][j]);
        if(db[N][j] + 1 < df[N][j]) ans = min(ans, db[N][j]);
    }

    if(ans == LLONG_MAX) cout << -1 << "\n";
    else cout << ans + 2 << "\n";

    return 0;
}
