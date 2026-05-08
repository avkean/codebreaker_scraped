#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1005;

ll N,grid[maxn][maxn];
ll f2[maxn][maxn],f5[maxn][maxn];
ll dp2[maxn][maxn],dp5[maxn][maxn];
char p2[maxn][maxn],p5[maxn][maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<=N;i++) for(int j=1;j<=N;j++) cin >> grid[i][j];

    for(int i=1;i<=N;i++) for(int j=1;j<=N;j++){
        if(grid[i][j]==0) continue;
        ll cnt=0,tmp=grid[i][j];
        while(tmp%2==0){
            cnt++;
            tmp /= 2;
        }
        f2[i][j] = cnt;
        cnt = 0;tmp=grid[i][j];
        while(tmp%5==0){
            cnt++;
            tmp /= 5;
        }
        f5[i][j] = cnt;
    }
    memset(dp2,-1,sizeof(dp2));memset(dp5,-1,sizeof(dp5));
    if(grid[1][1]!=0){
        dp2[1][1] = f2[1][1];
        dp5[1][1] = f5[1][1];
    }
    for(int j=2;j<=N;j++){
        if(grid[1][j]==0) continue;
        if(dp2[1][j-1]!=-1){
            dp2[1][j] = dp2[1][j-1]+f2[1][j];
            p2[1][j] = 'R';
        }
        if(dp5[1][j-1]!=-1){
            dp5[1][j] = dp5[1][j-1]+f5[1][j];
            p5[1][j] = 'R';
        }
    }
    for(int i=2;i<=N;i++){
        if(grid[i][1]==0) continue;
        if(dp2[i-1][1]!=-1){
            dp2[i][1] = dp2[i-1][1]+f2[i][1];
            p2[i][1] = 'D';
        }
        if(dp5[i-1][1]!=-1){
            dp5[i][1] = dp5[i-1][1]+f5[i][1];
            p5[i][1] = 'D';
        }
    }
    for(int i=2;i<=N;i++) for(int j=2;j<=N;j++){
        if(grid[i][j]==0) continue;
        dp2[i][j] = LLONG_MAX;
        if(dp2[i-1][j]!=-1 && dp2[i-1][j]+f2[i][j]<dp2[i][j]){
            dp2[i][j] = dp2[i-1][j]+f2[i][j];
            p2[i][j] = 'D';
        }
        if(dp2[i][j-1]!=-1 && dp2[i][j-1]+f2[i][j]<dp2[i][j]){
            dp2[i][j] = dp2[i][j-1]+f2[i][j];
            p2[i][j] = 'R';
        }
        if(dp2[i][j]==LLONG_MAX) dp2[i][j] = -1;
        dp5[i][j] = LLONG_MAX;
        if(dp5[i-1][j]!=-1 && dp5[i-1][j]+f5[i][j]<dp5[i][j]){
            dp5[i][j] = dp5[i-1][j]+f5[i][j];
            p5[i][j] = 'D';
        }
        if(dp5[i][j-1]!=-1 && dp5[i][j-1]+f5[i][j]<dp5[i][j]){
            dp5[i][j] = dp5[i][j-1]+f5[i][j];
            p5[i][j] = 'R';
        }
        if(dp5[i][j]==LLONG_MAX) dp5[i][j] = -1;
    }

    ll ans = LLONG_MAX;
    if(dp2[N][N]!=-1) ans = min(ans,dp2[N][N]);
    if(dp5[N][N]!=-1) ans = min(ans,dp5[N][N]);
    pair<ll,ll> found = {-1,-1};
    for(int i=1;i<=N;i++) for(int j=1;j<=N;j++){
        if(grid[i][j]==0) found = {i,j};
    }
    if(found.first!=-1 && ans!=0){
        cout << "1\n";
        for(int i=1;i<found.first;i++) cout << "D";
        for(int i=1;i<N;i++) cout << "R";
        for(int i=found.first;i<N;i++) cout << "D";
        return 0;
    }
    cout << ans << '\n';
    vector<char> ans2;
    if(ans==dp2[N][N]){
        ll x = N,y = N;
        while(x!=1 || y!=1){
            ans2.push_back(p2[x][y]);
            if(p2[x][y]=='D') --x;
            else --y;
        }
    }
    else if(ans==dp5[N][N]){
        ll x = N,y = N;
        while(x!=1 || y!=1){
            ans2.push_back(p5[x][y]);
            if(p5[x][y]=='D') --x;
            else --y;
        }
    }
    reverse(ans2.begin(),ans2.end());
    for(char c:ans2) cout << c;
}