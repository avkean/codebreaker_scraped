#include<bits/stdc++.h>
using namespace std;

int r,c,xone,xtwo;
char grid[1500][1500];
int dir[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
int counter;
queue<pair<int,int>>q;
pair<int,int>visited[1500][1500];

string bfs(int x,int y){
    q.push({x,y});
    visited[x][y]={x,y};

    while(q.size()>0){
        int curi = q.front().first;
        int curj = q.front().second;
        q.pop();
        for(int k = 0;k<4;k++){
            int nexti = curi + dir[k][0];
            int nextj = curj + dir[k][1];
            int tempi = ((nexti%r)+r)%r;
            int tempj = ((nextj%c)+c)%c;
            if(grid[tempi][tempj] == '#'){
                continue;
            }
            if(visited[tempi][tempj] != make_pair(-674221,-674221) && visited[tempi][tempj] != make_pair(nexti,nextj)){
                return "Yes";
            }
            if(visited[tempi][tempj] == make_pair(-674221,-674221)){
                visited[tempi][tempj] = {nexti,nextj};
                q.push({nexti,nextj});
            }
        }
    }   
    return "No";
}
//tung tung tung sahur
//lirili larila
int main(){
    cin >> r >> c >> xone >> xtwo;
    for(int i = r-1;i>=0;i--){
        for(int j = 0;j<c;j++){
            visited[i][j] = {-674221,-674221};
            cin>>grid[i][j];
        }
    }
    cout<<bfs(xtwo,xone);
}