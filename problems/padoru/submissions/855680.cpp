#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pi pair<int,int>
#define f(i,n) for(int i = 0; i < n; i++)
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define elif else if
#define endl '\n'
#define mem(v,x) memset((v), (long long)(x), sizeof((v)))


void solve(){
	int r,c;cin>>r>>c;
    int g[r+8][c+8];mem(g,0);
    int dp[r+8][c+8];
    f(i,r){
        f(z,c){
            dp[i][z] = INT_MAX;
        }
    }
    f(i,r){
        f(z,c){
            cin>>g[i][z];//this is the grid
        }
    }

    int dir[4][2] = {{1,0},{-1,0},{0,-1},{0,1}};//direction array

    //can run djikstra on a grid(yes)
    priority_queue<pair<int,pi>, vector<pair<int,pi> >, greater<pair<int,pi> > > pq;
    dp[0][0] = 0;
    pq.push({0,{0,0}});
    while(!pq.empty()){
        pi coords = pq.top().second;
        int dist = pq.top().first;
        pq.pop();

        if(dp[coords.first][coords.second] < dist){
            continue;
        }

        f(i,4){
            int nexti = coords.first + dir[i][0]; int nextj = coords.second + dir[i][1];
            if(nexti < 0 || nexti >= r || nextj < 0 || nextj >= c) continue;
            int distx = dist;
            if(g[coords.first][coords.second] == 1){
                if(i < 2) distx++;
            }else{
                if(i >= 2) distx++;
            }

            if(dp[nexti][nextj] > dist){
                dp[nexti][nextj] = distx;
                pq.push({distx,{nexti,nextj}});
            }
        }
    }
    /*
    f(i,r){
        f(z,c){
            cout << dp[i][z] << " ";
        }
        cout << endl;
    }
    */
    cout << dp[r-1][c-1];
}


signed main(){
	haruka;
	solve();
}