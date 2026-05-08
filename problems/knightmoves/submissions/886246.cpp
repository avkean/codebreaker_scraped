#include <bits/stdc++.h>
#define int long long
using namespace std;
bool a[55][55];
int dist[55][55];
int dx[] = {-2,-2,-1,-1,1,1,2,2};
int dy[] = {-1,1,-2,2,-2,2,-1,1};
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    int kr, kc, pr, pc;
    cin >> kr >> kc >> pr >> pc;
    int t;
    cin >> t;
    for(int i = 0; i < t; i++)
    {
        int x, y;
        cin >> x >> y;
        a[x][y] = true;
    }
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            dist[i][j] = -1;
        }
    }
    queue<pair<int,int>> q;
    dist[kr][kc] = 0;
    q.push({kr,kc});
    while(!q.empty())
    {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        for(int k = 0; k < 8; k++)
        {
            int nx = x+dx[k];
            int ny = y+dy[k];
            if(nx >= 1 && nx <= n && ny >= 1 && ny <= n && !a[nx][ny] && dist[nx][ny] == -1)
            {
                dist[nx][ny] = dist[x][y]+1;
                q.push({nx,ny});
            }
        }
    }
    cout << dist[pr][pc];
}
