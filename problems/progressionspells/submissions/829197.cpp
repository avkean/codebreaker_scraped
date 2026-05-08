#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
ll n,k;
const int maxn=3e6+5;
ll a[maxn];

void Input()
{
    cin>>n>>k;
    for (int i=1;i<=n;i++)  cin>>a[i];
}

ll ans=0;
ll d[maxn];
void Bai()
{
    ll sum=0,sl=0;
    for (int i=n;i>=1;i--)
    {
        k=min((ll)i,k);
        sl-=d[i];
        sum-=sl;
        a[i]-=sum;
      //  cout<<sum<<" "<<sl<<" ";
       // cout<<a[i]<<" ";
        if (a[i]>0)
        {
            ll dem=(a[i]-1)/k+1;
            sl+=dem;
            d[max(0LL,i-k-1)]+=dem;
            sum+=k*dem;
            ans+=dem;
          //  cout<<dem<<"\n";
        }
    //    cout<<ans<<"\n";
        cout<<"\n";
    }
    cout<<ans;
}

int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
