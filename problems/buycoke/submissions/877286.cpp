#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define fi first
#define se second

int memo[155][199][55];
int C,money;

int getn1(int c,int n5,int n10){
    int now=money-8*(C-c);
    return now-5*n5-10*n10;
}

int dp(int c,int n5,int n10){
    if(n5<0 || n10<0) return 1e9;
    if(c==0) return 0;
    if(memo[c][n5][n10]!=-1) return memo[c][n5][n10];
    int re=1e9;
    int n1=getn1(c,n5,n10);
    if(n1>=8) re=min(re,dp(c-1,n5,n10)+8);
    if(n1>=3 && n5>=1) re=min(re,dp(c-1,n5-1,n10)+4);
    if(n1>=3 && n10>=1) re=min(re,dp(c-1,n5+1,n10-1)+4);
    if(n5>=2) re=min(re,dp(c-1,n5-2,n10)+2);
    if(n10>=1) re=min(re,dp(c-1,n5,n10-1)+1);
    return memo[c][n5][n10]=re;
}

int main(){
    int t;
    cin>>t;
    while(t--){
        int n1,n5,n10; cin>>C>>n1>>n5>>n10;
        money=n1+n5*5+n10*10;
        memset(memo,-1,sizeof(memo));
        cout<<dp(C,n5,n10)<<"\n";
    }
}