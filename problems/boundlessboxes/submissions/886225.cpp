#include <bits/stdc++.h>
#define int long long
using namespace std;
int d[1005][1005];
int dx[] = {-1,1,0,0,1,1,-1,-1};
int dy[] = {0,0,-1,1,1,-1,1,-1};
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m, s;
    cin >> n >> m >> s;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            d[i][j] = -1;
        }
    }
    queue<pair<int,int>> q;
    for(int i = 0; i < s; i++)
    {
        int r, c;
        cin >> r >> c;
        d[r][c] = 0;
        q.push({r,c});
    }
    int nas = 0;
    while(!q.empty())
    {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        for(int k = 0; k < 8; k++)
        {
            int nx = x+dx[k];
            int ny = y+dy[k];
            if(nx >= 1 && nx <= n && ny >= 1 && ny <= m)
            {
                if(d[nx][ny] == -1)
                {
                    d[nx][ny] = d[x][y]+1;
                    nas = max(nas, d[nx][ny]);
                    q.push({nx,ny});
                }
            }
        }
    }
    cout << nas+1;
}
