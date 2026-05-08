#include <bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define mp make_pair
#define ll long long

ll n,k;
vector<ll>s, c;
// vector<vector<vector<ll>>> memo(5005, vector<vector<ll>>(5005, vector<ll>(5005, -1)));
ll memo[5005][2][5005];
ll dp(int idx, int status, int affected){
    if(idx>n)return 0;
    if(affected>k)return (ll)-1e15;
    if(memo[idx][status][affected] != (ll)-1e15)return memo[idx][status][affected];
    ll cur;
    if(status){
        //on
        cur = dp(idx+1, 1, affected+1)+s[idx];
        //off
        cur = max(dp(idx+1 , 0, affected)-c[idx]*c[idx+1]+s[idx], cur);
    }
    else{
        //on
        cur=dp(idx+1, 1, affected+1)-c[idx+1]*c[idx];
        //off
        cur=max(dp(idx+1 , 0, affected), cur);
    }
    return memo[idx][status][affected]=cur;
    
}

int main(){
    for(int i=0;i<5005;i++){
        for(int j=0;j<2;j++){
            for(int k=0;k<5005;k++){
                memo[i][j][k]=(ll)-1e15;
            }
        }
    }
    cin>>n>>k;
    c.resize(n+2, 0);
    s.resize(n+2, 0);
    for(int i=1;i<=n;i++)cin>>c[i];
    for(int i=1;i<=n;i++){
        cin>>s[i];
    }
    ll ans = dp(0, 0, 0);
    cout<<ans;
}
