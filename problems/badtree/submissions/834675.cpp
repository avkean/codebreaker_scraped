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
const int maxn=2e5+5;

set <int> s;
map<int,ll> d;
ll ans=0;
void Input()
{
    cin>>n;
    for (int i=1,x;i<=n;i++)
    {
        cin>>x;
        if (s.empty())
        {
            s.insert(x);
            continue;
        }
        auto it=s.lower_bound(x);
        int l=0,r=0;
        if (it!=s.end()) r=*it;
        if (it!=s.begin())
        {
            it--;
            l=*it;
        }
        d[x]=1+max(d[l],d[r]);
        ans+=d[x];
        s.insert(x);
    }

    cout<<ans;
}


void Bai()
{

}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
