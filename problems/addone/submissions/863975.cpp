#include <iostream>
using namespace std;
using ll=long long;

const ll mod=1e9+7;
ll dp[10][int(2e5+1)][10];

void driver()
{
    string N; int M; cin>>N>>M;
    ll ans=0;
    for (char c:N)
    {
        int x=int(c-'0');
        for (int i=0; i<10; i++) ans+=dp[x][M][i];
        ans%=mod;
    }
    cout<<ans<<endl;
}

int main()
{
    for (int i=0; i<10; i++) dp[i][0][i]=1;
    for (int j=1; j<=int(2e5); j++)
    {
        for (int i=0; i<10; i++)
        {
            for (int k=0; k<9; k++) dp[i][j][k+1]+=dp[i][j-1][k];
            dp[i][j][0]+=dp[i][j-1][9];
            dp[i][j][1]+=dp[i][j-1][9];
            for (int k=0; k<10; k++) dp[i][j][k]%=mod;
        }
    }
    int T; cin>>T;
    while (T--) driver();
    return 0;
}