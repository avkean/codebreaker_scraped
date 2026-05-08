#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
ll n,k,x;
const int maxn=5e3+5;
const ll mod=1e9+7;
ll dp[maxn][maxn];
void Input()
{
    cin>>n>>k>>x;
    for (int j=0;j<=x;j++)
        dp[1][j]++;
    for (int i=2;i<=n;i++)
    {
        ll pt=0,sum=0;
        for (int j=0;j<=k;j++)
        {
            pt++;
            sum+=dp[i-1][j];
            sum%=mod;
            if (pt>x+1) sum=(sum-dp[i-1][j-x-1]+mod)%mod,pt--;
            dp[i][j]+=sum;
            dp[i][j]%=mod;
        }

    }
}

void Bai()
{
    cout<<dp[n][k];
}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
