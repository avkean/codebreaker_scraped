#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define fi first
#define se second

ll memo[505][505];

ll dp(int n,int sum){
    if(sum==0) return 1;
    if(n<0) return 0;
    if(sum<0) return 0;
    if(memo[n][sum]!=-1) return memo[n][sum];
    ll take = dp(n-1,sum-n);
    ll notake = dp(n-1,sum);
    return memo[n][sum]=take+notake;
}

int main(){
    int n; cin>>n;
    for(int i=0;i<505;i++){
        for(int j=0;j<505;j++){
            memo[i][j]=-1;
        }
    }
    cout<<dp(n-1,n);
}