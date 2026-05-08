#include <iostream>
#define upd(x) dp[i][j]=max(dp[i][j], x)
using namespace std;
using ll=long long;

const int N=3013;
int n, m;
ll a[N], b[N];
ll dp[N][N]={0};
ll pre1[N], pre2[N], pre3[N], pre4[N];

void driver()
{
    cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>a[i];
    for (int i=1; i<=n; i++) cin>>b[i];
    for (int i=0; i<=n; i++)
    {
        pre1[i]=pre2[i]=pre3[i]=pre4[i]=-1e18;
        for (int j=0; j<=m; j++) dp[i][j]=0;
    }
    
    for (int i=0; i<=n; i++)
    {
        for (int j=0; j<=i; j++)
        {
            if (i>0)
            {
                upd(dp[i-1][j]);
                upd(pre1[i-j]-a[i]-b[i]);
                upd(pre2[i-j]+a[i]-b[i]);
                upd(pre3[i-j]-a[i]+b[i]);
                upd(pre4[i-j]+a[i]+b[i]);
            }
            pre1[i-j]=max(pre1[i-j], dp[i][j]+a[i+1]+b[i+1]);
            pre2[i-j]=max(pre2[i-j], dp[i][j]+a[i+1]-b[i+1]);
            pre3[i-j]=max(pre3[i-j], dp[i][j]-a[i+1]+b[i+1]);
            pre4[i-j]=max(pre4[i-j], dp[i][j]-a[i+1]-b[i+1]);
        }
    }
    cout<<dp[n][m]<<endl;
}

int main()
{
    int t; cin>>t;
    while (t--) driver();
    return 0;
}