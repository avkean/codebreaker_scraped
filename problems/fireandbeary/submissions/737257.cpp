#include <bits/stdc++.h>
using namespace std;
#define int long long
#define all(x) (x).begin(),(x).end()

typedef pair<int,int> ppi;
typedef vector<int> vi;
typedef vector<vector<int>> vvi;

const int mxn = 2000;
bool visited[mxn][mxn];
vvi dist(mxn, vi(mxn, INT_MAX));
vector<string> grid;
int r, c;

void bfs(int i, int j, int add){
    
    memset(visited, false, sizeof(visited));
    int dx[4] = {1,-1,0,0};
    int dy[4] = {0,0,1,-1};
    
    queue<ppi> q;
    q.push({i, j});
    dist[i][j] = 0;
    visited[i][j] = true;
    
    while(!q.empty()){
        
        auto [x, y] = q.front();
        q.pop();
        
        for(int k = 0; k < 4; k++){
            
            int a = x+dx[k], b = y+dy[k];
            
            if(a > r+1 || a < 0 || b > c+1 || b < 0)
                continue;
            
            if(add == 2 && grid[a][b] == '@')
                continue;
            
            if(dist[a][b] <= dist[x][y]+add || visited[a][b])
                continue;
                
            dist[a][b] = dist[x][y]+add;
            visited[a][b] = true;
            q.push({a, b});
            
        }
        
    }
    
}

int32_t main() {
	
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
    cin>>r>>c;
    
    grid.assign(r+2, string(c+1, '.'));
    for(int i = 1; i <= r;i++)
        for(int j = 1; j <= c; j++)
            cin>>grid[i][j];
      
    for(int i = 1; i <= r; i++)
        for(int j = 1; j <= c; j++)
            if(grid[i][j] == 'F')
                bfs(i, j, 1);
    
    for(int i = 1; i <= r; i++)
        for(int j = 1; j <= c; j++)
            if(grid[i][j] == 'B')
                bfs(i, j, 2);
    
    int ans = INT_MAX;
    for(int i = 0; i <= r+1; i++){
        if(visited[i][0]) ans = min(ans, dist[i][0]);
        if(visited[i][c+1]) ans = min(ans, dist[i][c+1]);
    }
    
    for(int i = 0; i <= c+1; i++){
        if(visited[0][i]) ans = min(ans, dist[0][i]);
        if(visited[r+1][i]) ans = min(ans, dist[r+1][i]);
    }
    
    if(ans == INT_MAX) cout<<-1;
    else cout<<ans;
	
	return 0;
}
