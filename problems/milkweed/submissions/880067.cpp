#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int X, Y, Mx, My;
    cin >> X >> Y >> Mx >> My;
    Mx--;My--;
    My = Y-My-1;
    char F[Y][X];
    pair<int, int> D[8] = {{0,1},{0,-1},{1,0},{-1,0},{-1,-1},{-1,1},{1,1},{1,-1}};
    bool V[Y][X];
    int v = 1;
    memset(V, 0, sizeof(V));
    V[My][Mx] = 1;
    for(int i = 0; i < Y; i++){
        cin >> F[i];
        for(int j = 0; j < X;j++){
            if (F[i][j] == '*') V[i][j] = 1,v++;
        }
    }
    queue<pair<int,int>>q1,q2;
    q1.push({My,Mx});
    int x = 0;
    while (v < X*Y){
        while (!q1.empty()){
            pair<int, int> t = q1.front();
            q1.pop();
            for (pair<int,int>d : D){
                if (t.first+d.first < Y && t.first+d.first >= 0 && t.second+d.second < X && t.second+d.second >= 0 && !V[t.first+d.first][t.second+d.second]) q2.push({t.first+d.first,t.second+d.second}),V[t.first+d.first][t.second+d.second]=1,v++;
            }
        }
        swap(q1,q2);
        x++;
    }
    cout << x;
    
    
}