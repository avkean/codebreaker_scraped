#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int H, W, X, Y, T; cin >> H >> W >> X >> Y >> T;
    X--, Y--;
    vector<vector<int>> a(H,vector<int>(W));
    for (int i=0;i<H;i++) for (int j=0;j<W;j++) cin >> a[i][j];
    vector<vector<int>> vis(H,vector<int>(W,0));
    queue<pair<int,int>> q;
    int start=a[X][Y];
    q.push({X,Y});
    vis[X][Y]=1;
    int dx[4]={1,-1,0,0};
    int dy[4]={0,0,1,-1};
    while (!q.empty()){
        pair<int,int> point=q.front(); q.pop();
		int x=point.first, y=point.second;
        for (int k=0;k<4;k++){
            int nx=x+dx[k],ny=y+dy[k];
            if (nx>=0 and nx<H and ny>=0 and ny<W and !vis[nx][ny]){
                if (abs(a[nx][ny]-start)<=T){
                    vis[nx][ny]=1;
                    q.push({nx,ny});
                }
            }
        }
    }
    for (int i=0;i<H;i++){
        for (int j=0;j<W;j++)
            cout << vis[i][j];
        cout << '\n';
    }
}