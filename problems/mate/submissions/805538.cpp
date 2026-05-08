#include <bits/stdc++.h>
using namespace std;
typedef int ll;
const ll maxn = 1e6+5;

ll R,C;
string grid[maxn];
queue<array<ll,4>> q;
vector<vector<vector<ll>>> dist;


int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> R >> C;
    for(int i=0;i<R;i++) cin >> grid[i];

    dist = vector<vector<vector<ll>>>(R,vector<vector<ll>>(C,vector<ll>(4,INT_MAX)));
    for(int i=0;i<R;i++) for(int j=0;j<C;j++){
        if(grid[i][j]=='M'){
            q.push({0,0,i,j});
        }
    }
    while(!q.empty()){
        ll m = q.front()[0];
        ll l = q.front()[1];
        ll r = q.front()[2];
        ll c = q.front()[3];
        q.pop();

        if(r<0 || r>=R) continue;
        if(c<0 || c>=C) continue;
        vector<char> lol = {'M','A','T','E'};
        ll up = find(lol.begin(),lol.end(),grid[r][c])-lol.begin();
        if(l+1==up) l = up;
        if(dist[r][c][l]!=INT_MAX) continue;
        dist[r][c][l] = m;

        ll dx[] = {-1,1,0,0};
        ll dy[] = {0,0,-1,1};
        for(int i=0;i<4;i++) q.push({m+1,l,r+dx[i],c+dy[i]});
    }
    ll ans = INT_MAX;
    for(int i=0;i<R;i++) for(int j=0;j<C;j++) ans = min(ans,dist[i][j][3]);
    cout << ans << '\n';
}
