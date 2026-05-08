#include <iostream>
#include <set>
using namespace std;

const int MN=1013;
int n;
int m, r[MN];
set<int> p[MN];
int dp[MN][MN], ppre[MN], psuf[MN], mpre[MN], msuf[MN];

int main()
{
    cin>>n;
    for (int i=1; i<=n; i++)
    {
        int x; cin>>x;
        p[x].insert(i);
    }
    cin>>m;
    for (int i=1; i<=m; i++)
    {
        cin>>r[i];
        for (int j=1; j<=n; j++) dp[i][j]=1e9;
    }
    ppre[0]=mpre[0]=1e9; psuf[n+1]=msuf[n+1]=1e9;
    for (int j:p[r[1]]) dp[1][j]=0;
    for (int i=1; i<=n; i++)
    {
        ppre[i]=min(ppre[i-1], dp[1][i]+i);
        mpre[i]=min(mpre[i-1], dp[1][i]-i);
        //cerr<<i<<": "<<ppre[i]<<' '<<mpre[i]<<endl;
    }
    for (int i=n; i; i--)
    {
        psuf[i]=min(psuf[i+1], dp[1][i]+i);
        msuf[i]=min(msuf[i+1], dp[1][i]-i);
        //cerr<<i<<": "<<psuf[i]<<' '<<msuf[i]<<endl;
    }
    for (int i=2; i<=m; i++)
    {
        for (int j:p[r[i]])
        {
            dp[i][j]=min(min(mpre[j]+j, ppre[j]+n-j), min(psuf[j]-j, msuf[j]+n+j));
        }
        for (int j=1; j<=n; j++)
        {
            ppre[j]=min(ppre[j-1], dp[i][j]+j);
            mpre[j]=min(mpre[j-1], dp[i][j]-j);
        }
        for (int j=n; j; j--)
        {
            psuf[j]=min(psuf[j+1], dp[i][j]+j);
            msuf[j]=min(msuf[j+1], dp[i][j]-j);
        }
    }
    int ans=1e9;
    for (int j:p[r[m]]) ans=min(ans, dp[m][j]);
    cout<<ans<<endl;
    return 0;
}