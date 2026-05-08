#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

int n;
const int maxn=1e3+5;
struct ish
{
    int w,s,h;
} a[maxn];

bool cmp(ish x,ish y)
{
    return x.w + x.s < y.w + y.s;
}

int Max=0;
void Input()
{
    cin>>n;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i].w>>a[i].s>>a[i].h;
        Max = max(Max, a[i].w + a[i].s);
    }
    sort(a+1,a+n+1,cmp);
}

int dp[maxn*2], ans=0;
void Bai()
{
    for (int j=0;j<=Max;j++) dp[j]=-1e9;
    dp[0]=0;

    for (int i=1;i<=n;i++)
    {
        for (int j=Max;j>=a[i].w;j--)
        {
            if (dp[j-a[i].w]>=0 && j-a[i].w<=a[i].s)
            {
                dp[j]=max(dp[j],dp[j-a[i].w]+a[i].h);
            }
        }
    }

    for (int j=0;j<=Max;j++)
        ans=max(ans,dp[j]);

    cout<<ans<<"\n";
}

int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
