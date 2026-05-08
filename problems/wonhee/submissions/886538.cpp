#include<bits/stdc++.h>
using namespace std;
vector<vector<vector<int> > > dir;
vector<vector<int> > v;
int ans = 0;
int n;
vector<int> a1;
vector<int> b1;
vector<pair<int,int> > q1;
vector<int> dir1;
int ct = 0;
void dfs(int x,int y){

    v[x][y] = 1;
    if (x>0 and y>0 and x<=n and y<=n) ct++;
    for (int i = 0;i<4;i++){
        int x1 = x+a1[i];
        int y1 = y+b1[i];

        if (x1<0 or y1<0 or y1>n+1 or x1>n+1)continue;

        if (dir[x1][y1][dir1[i]]==1 and v[x1][y1]==0) dfs(x1,y1);

    }
}
signed main(){
    int q;
    cin>>n>>q;
   dir.resize(n+2);
   v.resize(n+2);
   dir1.push_back(1);
   dir1.push_back(0);
   dir1.push_back(3);
   dir1.push_back(2);
   for (int i = 0;i<n+2;i++) v[i].assign(n+2,0);
    for (int i = 0;i<n+2;i++) dir[i].resize(n+2);
    for (int i = 0;i<n+2;i++){
            for (int j = 0;j<n+2;j++){
        dir[i][j].assign(4,1);
            }
    }
    a1.push_back(0);
    a1.push_back(0);
    a1.push_back(1);
    a1.push_back(-1);
     b1.push_back(-1);
    b1.push_back(1);
    b1.push_back(0);
    b1.push_back(0);
    for (int i = 0;i<q;i++){
        int a,b;
        char c;
        cin>>a>>b>>c;
        q1.push_back(make_pair(a,b));
        dir[a][b].clear();
        dir[a][b].assign(4,0);
        if (c=='U') dir[a][b][3] = 1;
        if (c=='D') dir[a][b][2] = 1;
        if (c=='L') dir[a][b][0] = 1;
        if (c=='R') dir[a][b][1] = 1;

    }


    dfs(0,0);
 
    vector<int> ans;
    ans.push_back(n*n-ct);
    for (int i =q-1;i>0;i--){
        dir[q1[i].first][q1[i].second].clear();
        dir[q1[i].first][q1[i].second].assign(4,1);
        if (v[q1[i].first][q1[i].second]==0){
            bool yay = false;
            for (int j =0;j<4;j++){
                int x1 = q1[i].first+a1[j];
                int y1 = q1[i].second+b1[j];
                if (x1<0 or y1<0 or x1>n+1 or y1>n+1) continue;
                if (v[x1][y1]==1) yay = true;
            }
            if (yay){
                  
                dfs(q1[i].first,q1[i].second);
            }
        }
       ans.push_back(n*n-ct);
    }
    for (int i = ans.size()-1;i>=0;i--) cout<<ans[i]<<"\n";



}
