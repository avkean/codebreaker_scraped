#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
int n;
const int maxn=3e5+5;
ll a[maxn],b[maxn];
void Input()
{
    cin>>n;
    for (int i=1;i<=n;i++)
        cin>>a[i],b[i]=a[i];
    sort(b+1,b+n+1);
}

ll ans=0;
void Bai()
{
    int l=1;
    for (int i=1,Max=0;i<=n;i++)
    {
        Max=max((ll)Max,a[i]);
        if (Max==b[i])
        {
            for (;l<i;l++)
                ans=max(ans,b[l+1]-b[l]);
            l++;
        }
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
