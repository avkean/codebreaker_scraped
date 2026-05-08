#include <bits/stdc++.h>
#define int long long
using namespace std;

int r, c;
vector<string> grid;
bool visited[105][105];

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

void dfs(int i, int j) {
    visited[i][j]=true;
    for (int d=0;d<4;d++){
        int ni=i+dr[d];
        int nj=j+dc[d];
        if (ni >= 0 && ni < r && nj >= 0 && nj < c) {
            if (!visited[ni][nj] && grid[ni][nj] == 'H') {
                dfs(ni, nj);
            }
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cin >> r >> c;
	grid.resize(r);
    for (int i=0;i<r;i++){
        cin >> grid[i];
    }
    int pools=0;
    for (int i=0;i<r;i++){
        for (int j=0;j<c;j++){
            if ((grid[i][j]=='H')&&(!visited[i][j])){
                dfs(i,j);
                pools++;
            }
        }
    }
    cout << "Oh, bother. There are " << pools << " pools of hunny.";
}