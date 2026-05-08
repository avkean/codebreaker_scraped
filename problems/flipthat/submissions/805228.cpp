#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;

int n,m;
const int maxn=1e6+5,maxm=5e5+5;
ll a[maxn],b[maxm];


void Input()
{
    cin>>n>>m;
    for (int i=1;i<=n;i++)  cin>>a[i];
    for (int i=1;i<=m;i++)  cin>>b[i];

    sort(b+1,b+m+1);

}

int gcd(int a,int b)
{
    if (b==0)   return a;
    return gcd(b,a%b);
}

ll uoc=1,u[maxn],v[maxn],ans=0;
ll dp[maxn][2];
void Bai()
{
    uoc=b[1];
    for (int i=2;i<=m;i++)  uoc=gcd(uoc,b[i]);

    for (int i=1;i<=uoc;i++)
        dp[i][0]=a[i],dp[i][1]=-a[i];

    for (int i=uoc+1;i<=n;i++)
    {
        dp[i][0]=max(dp[i-uoc][0]+a[i],dp[i-uoc][1]-a[i]);
        dp[i][1]=max(dp[i-uoc][1]+a[i],dp[i-uoc][0]-a[i]);
    }

    ll L=0,R=0;
    for (int i=n;i>n-uoc;i--)
    {
        L+=dp[i][0];
        R+=dp[i][1];
    }
    cout<<max(L,R);
    return;


    for (int i=1;i<=n;i++)  cout<<dp[i][0]<<" ";
    cout<<"\n";
    for (int i=1;i<=n;i++)  cout<<dp[i][1]<<" ";
}

int main()
{
    Init();
    Input();
    Bai();
    return 0;
}

