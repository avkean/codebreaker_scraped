//read edi

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 105;

ll E,W,X[maxn][maxn];
ll C[maxn][maxn],tmp[maxn];

ll memo[maxn][maxn];
ll dnc(ll l,ll r){
    if(l==r) return 0;
    if(memo[l][r]!=-1) return memo[l][r];
    memo[l][r] = LLONG_MAX;
    for(int x=l;x<r;x++){
        memo[l][r] = min(memo[l][r],
        dnc(l,x)+dnc(x+1,r)+2*(C[l][x]+C[x+1][r]-2*C[l][r]));
    }
    return memo[l][r];
}
void solve(ll tnum){
    cin >> E >> W;
    for(int i=1;i<=E;i++) for(int j=1;j<=W;j++) cin >> X[i][j];
    for(int l=1;l<=E;l++){
        for(int w=1;w<=W;w++) tmp[w] = X[l][w];
        for(int r=l;r<=E;r++){
            C[l][r] = 0;
            for(int w=1;w<=W;w++){
                tmp[w] = min(tmp[w],X[r][w]);
                C[l][r] += tmp[w];
            }
        }
    }
    memset(memo,-1,sizeof(memo));
    cout << "Case #" << tnum << ": ";
    cout <<  dnc(1,E)+2*C[1][E] << '\n';
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    ll t;cin >> t;
    for(int i=1;i<=t;i++){
        solve(i);
    }
}



