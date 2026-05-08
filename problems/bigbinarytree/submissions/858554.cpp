#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}


typedef long long ll;
ll n,d,dmax=0,dmin=0;
const int maxn=1e6+5;
void Input()
{
    cin>>n>>d;
    dmax=n*(n-1)/2;
    ll hi=n;
    for (ll i=0;i<=20;i++)
    {
        ll bien=min(1LL<<i,hi);
        hi=max(hi-(1LL<<i),0LL);
        dmin+=bien*i;
    }
    //cout<<dmin<<"\n\n\n";
}

ll a[maxn];

vector <int> g[maxn];
int p[maxn];
void Bai()
{
    if (d<dmin||dmax<d)
    {
        cout<<"NO";
        return;
    }

    ll tmp=dmax;
    for (int i=1;i<n;i++)
        a[i]=1;
    ll l=1,r=n-1;


    while (tmp>d)
    {

        if (r<=l)    break;
        if (tmp-(r-l)>=d)
        {
            tmp-=r-l;
            a[r]--;
            if (a[r]==0)    r--;
            a[l]++;
            if (a[l]==1LL<<l) l++;
        }
        else
        {
            for (;l<=r;l++)
                if (tmp-(r-l)==d)
                {
                    tmp-=r-l;
                    a[l]++;
                    a[r]--;
                    break;
                }
        }
    }

    ll bien=2;
    g[0].push_back(1);
    for (int i=1;i<n;i++)
    {
        if (a[i]>0)
        {
            for (int j=0;j<a[i];j++)
            {
                g[i].push_back(bien+j);
                p[bien+j]=g[i-1][j/2];
            }
            bien+=a[i];
        }
    }
    cout<<"YES\n";
    for (int i=2;i<=n;i++)
        cout<<p[i]<<" ";


        return;
    cout<<"\n";
    for (int i=0;i<=n;i++)
        cout<<a[i]<<" ";

}

int main()
{
    Init();
    Input();
    Bai();
}
