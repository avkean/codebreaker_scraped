#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
typedef pair<ll,ll> pii;
const int maxn=4e6+5;
int n;
pii a[maxn];
ll s[maxn],s2[maxn];
void Input()
{
    cin>>n;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i].first;
        a[i].second=i;
    }

    sort(a+1,a+n+1);
    for (int i=1;i<=n;i++)
    {
        ll gt=a[i].first;
        s[i]=s[i-1]+gt;
        s2[i]=s2[i-1]+gt*gt;
    }
}

ll ans[maxn];
void Bai()
{
    for (int i=1;i<=n;i++)
    {
        auto [ai,id]=a[i];
        ans[id]=(i-1)*ai*ai-2*ai*(s[i-1])+s2[i-1];
        ans[id]-=(n-i)*ai*ai-2*ai*(s[n]-s[i])+s2[n]-s2[i];
    }

    for (int i=1;i<=n;i++)
        cout<<ans[i]<<" ";
}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
