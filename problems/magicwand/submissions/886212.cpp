#include <bits/stdc++.h>
#define int long long
using namespace std;
int a[1005][1005],visited[1005][1005];
int dx[] = {-1,1,0,0};
int dy[] = {0,0,-1,1};
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int h,w,xx,yy,t;
    cin >> h >> w >> xx >> yy >> t;
    for(int i = 1; i <= h; i++)
    {
        for(int j = 1; j <= w; j++)
        {
            cin >> a[i][j];
        }
    }
    int u = a[xx][yy];
    queue<pair<int,int>> q;
	visited[xx][yy] = 1;
    q.push({xx,yy});
    while(!q.empty())
    {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        for(int k = 0; k < 4; k++)
        {
            int nx = x+dx[k];
            int ny = y+dy[k];
            if(nx >= 1 && nx <= h && ny >= 1 && ny <= w)
            {
                if(!visited[nx][ny])
                {
                    if(abs(a[nx][ny]-u)<=t)
                    {
                        visited[nx][ny] = 1;
                        q.push({nx,ny});
                    }
                }
            }
        }
    }
    for(int i = 1; i <= h; i++)
    {
        for(int j = 1; j <= w; j++)
        {
            cout << visited[i][j];
        }
        cout << '\n';
    }
}
