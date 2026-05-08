#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define fi first
#define se second

int memo[200005][2];
vector<vector<int>> a(2,vector<int>(200000));

int dp(int n,int type){
    if(n==0) return 0;
    if(memo[n][type]!=-1) return memo[n][type];
    int same = max(dp(n-1,type),abs(a[type][n]-a[type][n-1]));
    int nosame = max(dp(n-1,(type+1)%2),abs(a[type][n]-a[(type+1)%2][n-1]));
    return memo[n][type]=min(same,nosame);
}

int main(){
    int n; cin>>n;
    for(int i=0;i<200005;i++){
        memo[i][0]=-1;
        memo[i][1]=-1;
    }
    for(int i=0;i<2;i++){
        for(int j=0;j<n;j++){
            cin>>a[i][j];
        }
    }
    cout<<min((dp(n-1,0)),dp(n-1,1));
}