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
ll n,q,cost;
const int maxn=1e5+5;
const ll inf=1e12;
pii a[maxn];
ll b[maxn];
void Input()
{
    cin>>n>>q>>cost;
    for (int i=1;i<=n;i++)  cin>>a[i].first>>a[i].second;
    for (int i=1;i<=n;i++)  cin>>b[i];
}

ll st[4*maxn][2][2]; //0: red, 1:blue

void Merge(int id)
{
    for (int i=0;i<2;i++)
        for (int j=0;j<2;j++)
            st[id][i][j]=min(min(st[2*id][i][0]+st[2*id+1][0][j],st[2*id][i][1]+st[2*id+1][1][j]),min(st[2*id][i][0]+st[2*id+1][1][j]+cost,st[2*id][i][1]+st[2*id+1][0][j]+cost));
}

void build(int id,int l,int r)
{
    if (l==r)
    {
        if (b[l]<=1)    st[id][0][0]=a[l].first;
        if (b[l]%2==0)   st[id][1][1]=a[l].second;
        return;
    }

    int m=(l+r)/2;
    build(2*id,l,m);
    build(2*id+1,m+1,r);

    Merge(id);
}

void update(int id,int l,int r,int x)
{
    if (x<l||r<x)   return;
    if (l==r)
    {
        st[id][0][0]=inf,st[id][1][1]=inf;
        if (b[l]<=1)    st[id][0][0]=a[l].first;
        if (b[l]%2==0)   st[id][1][1]=a[l].second;
        return;
    }

    int m=(l+r)/2;
    update(2*id,l,m,x);
    update(2*id+1,m+1,r,x);

    Merge(id);
}

ll best[2][2];
vector<vector<ll>> get(int id,int l,int r,int u,int v)
{
    if (v<l||r<u)   return {{0LL,0LL},{0LL,0LL}};

    vector <vector<ll>> d(2,vector<ll> (2));
    if (u<=l&&r<=v)
    {
        for (int i=0;i<2;i++)
            for (int j=0;j<2;j++)
                d[i][j]=st[id][i][j];
        return d;
    }
    int m=(l+r)/2;
    vector <vector<ll>> L=get(2*id,l,m,u,v),R=get(2*id+1,m+1,r,u,v);
    for (int i=0;i<2;i++)
        for (int j=0;j<2;j++)
            d[i][j]=min(min(L[i][0]+R[0][j],L[i][1]+R[1][j]),min(L[i][0]+R[1][j],L[i][1]+R[0][j])+cost);
    return d;
}
void Bai()
{
    for (int id=1;id<4*maxn;id++)
        for (int i=0;i<2;i++)
            for (int j=0;j<2;j++)
                st[id][i][j]=inf;
    build(1,1,n);
    for (int i=1;i<=q;i++)
    {
        ll t,x,y;
        cin>>t>>x>>y;
        x++;
        if (t==1)
        {
            b[x]=y;
            update(1,1,n,x);
        }
        else
        {
            y++;
            ll ans=inf;
            vector <vector <ll>> d=get(1,1,n,x,y);
            for (int i=0;i<2;i++)
                for (int j=0;j<2;j++)
                    ans=min(ans,d[i][j]);
            cout<<ans<<"\n";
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
