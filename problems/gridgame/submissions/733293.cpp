#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(0) cout << #x << " is " << x << endl;
const int INF = 1e18;
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 1e5 + 5;
struct pos{
    int x, y;
    pos(int X, int Y){
        x = X;
        y = Y;
    }
};
main(){
    int H, W, X, Y, K;
    cin >> H >> W >> X >> Y >> K;
    queue<pos> q;
    int dist[H][W];
    q.push({X, Y});
    memset(dist, -1, sizeof(dist));

    dist[X][Y] = 0;
    int gg[H][W];
    for(int i=0;i<H;i++) {
        for(int j=0;j<W;j++){
            char a;
            cin >> a;
            gg[i][j] = a - '0';
        }
    }
    int guy[K+5];
    vector<int> dx = {0, 0, 1, -1};
    vector<int> dy = {1, -1, 0, 0};
    bool gd = false;
    while(!q.empty()){
        auto p = q.front();
        q.pop();
        for(int i=0;i<4;i++){
            int nx = p.x + dx[i];
            int ny = p.y + dy[i];
            if(nx >= 0 && nx < H && ny >= 0 && ny < W){
                if(dist[nx][ny] == -1 && gg[nx][ny] == 0){
                    if(p.x == 0 && p.y == 0){
                        debug(nx)
                        debug(ny)
                    }
                    dist[nx][ny] = dist[p.x][p.y] + 1;
                    gd = true;
                    if(dist[nx][ny] == 1){
                        debug(nx)
                        debug(ny)
                        debug(p.x)
                        debug(p.y)
                        debug(dist[p.x][p.y])
                        debug(dist[nx][ny])
                    }
                    q.push({nx, ny});
                }
            }
        }
    }
    memset(guy, 0, sizeof(guy));
    for(int i=0;i<H;i++){
        for(int j=0;j<W;j++){
            debug(dist[i][j])
            if(dist[i][j] >= 0 && dist[i][j] <= K)guy[dist[i][j]]++;
        }
    }
    for(int i=2;i<=K;i++){
        guy[i] += guy[i-2];
    }
    for(int i=1;i<=K;i++) cout << (gd ? guy[i]: 0) << "\n";
}   