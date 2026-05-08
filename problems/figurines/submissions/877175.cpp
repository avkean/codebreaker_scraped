#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define fi first
#define se second

const int mod=998244353;
int memo[105][10005];
vector<int> c(105);

int dp(int n,int cost){
    if(cost==0) return 1;
    if(cost<0) return 0;
    if(n<0) return 0;
    if(memo[n][cost]!=-1) return memo[n][cost];
    int take = dp(n-1,cost-c[n]);
    int notake = dp(n-1,cost);
    take%=mod;
    notake%=mod;
    return memo[n][cost]=(take+notake)%mod; 
}

int main(){
    int n,m;
    cin>>n>>m;
    for(int i=0;i<n;i++){
        cin>>c[i];
    }
    for(int i=0;i<105;i++){
        for(int j=0;j<10005;j++){
            memo[i][j]=-1;
        }
    }
    cout<<dp(n-1,m);
}