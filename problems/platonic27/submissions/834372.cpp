#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define f first
#define s second
#define pb push_back
#define eb emplace_back
#define _ mxn

const int mxn=1e5+10;
int n, t;
int sm[_], dp[_][2];
signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n;
    for(int i=0;i<n&&cin>>t;i++)sm[t]+=t;
    dp[1][0]=0; dp[1][1]=sm[1];
    for(int i=2;i<=100005;i++){
        dp[i][0]=dp[i-1][1];
        dp[i][1]=max(dp[i-1][1], dp[i-2][1]+sm[i]);
    }
    cout<<dp[100004][1];
}