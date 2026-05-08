#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
ll n,m;
const int maxn=2e5+5;
ll a[maxn],b[maxn];
ll ans=0;
void Input()
{
    cin>>n>>m;
    for (int i=1;i<=n;i++)  cin>>a[i];
    for (ll i=1;i<=n;i++)  b[i]=a[i]-i*m;

}

vector <ll> v;
void Bai()
{
    for (int i=1;i<=n;i++)
    {
        if (b[i]<=0)
        {
            if (v.empty())
            {
                v.push_back(b[i]);
                continue;
            }
            auto it=upper_bound(v.begin(),v.end(),b[i],greater<ll>());
            if (it==v.end()) v.push_back(b[i]);
            else *it=b[i];
        }
    }

    cout<<n-v.size();
}
int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
