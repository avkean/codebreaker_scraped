#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
typedef pair<int,int> pii;
const int maxn=5e5+5;
int n,m;
int id[maxn],p[2*maxn],can[2*maxn];
ll sum[2*maxn];
void Input()
{
    cin>>n>>m;
    for (int i=1;i<=n;i++)
        id[i]=i,sum[i]=i,can[i]=1;
}

int findroot(int u)
{
    if (p[u]<=0) return u;
    return p[u]=findroot(p[u]);
}


void Union(int u,int v)
{
    ll tong=sum[u]+sum[v],keo=can[u]+can[v];
    sum[u]=0,sum[v]=0;
    if (p[u]<p[v])
        p[v]=u,sum[u]=tong,can[u]=keo;
    else
    {
        p[v]=min(p[u]-1,p[v]);
        p[u]=v;
        sum[v]=tong,can[v]=keo;
    }
}

void Bai()
{
    int bien=n;
    for (int i=1;i<=m;i++)
    {
        ll t,p,q;
        cin>>t>>p;

        if (t==3)
        {
            int u=findroot(id[p]);
            cout<<can[u]<<" "<<sum[u]<<"\n";
            continue;
        }
        cin>>q;
        int u=findroot(id[p]),v=findroot(id[q]);
        if (t==1)
        {
            if (u!=v)
                Union(u,v);
        }
        else
        {
            swap(p,q),swap(u,v);
            if (u!=v)
            {
                sum[v]-=q;
                can[v]--;
                id[q]=++bien;
                sum[id[q]]=q;
                can[id[q]]=1;
                Union(u,id[q]);
            }
        }
    }
}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
