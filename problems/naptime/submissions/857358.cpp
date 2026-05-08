#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef pair<int,int> pii;
typedef pair<int,pii> tri;
int n,m,r,c;
const int maxn=1e5+5;
const int maxr=1e6+5;
vector <int> d[maxr];
int dr[4]={-1,0,1,0},dc[4]={0,1,0,-1};
const int inf=2*maxr;
priority_queue <tri,vector<tri>,greater<tri>> pq;

pii a[maxn];

bool cmp(pii x,pii y)
{
    if (x.second==y.second) return x.first<y.first;
    return x.second<y.second;
}
void Input()
{
    cin>>n>>m>>r>>c;
    for (int i=1;i<=r;i++)
        d[i].resize(c+1,inf);

    for (int i=1;i<=n;i++) cin>>a[i].first>>a[i].second;
    sort(a+1,a+n+1,cmp);
    for (int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        d[u][v]=0;
        pq.push({0,{u,v}});
    }
}
int cnt[2*maxr];

int st[8*maxr];
void build(int id,int l,int r)
{
    if (l==r)
    {
        st[id]=cnt[l];
        return;
    }
    int m=(l+r)/2;
    build(2*id,l,m);
    build(2*id+1,m+1,r);
    st[id]=st[2*id]+st[2*id+1];
}

void update(int id,int l,int r,int x)
{
    if (r<x||x<l)   return;
    if (l==r)
    {
        st[id]--;
        return;
    }
    int m=(l+r)/2;
    update(2*id,l,m,x);
    update(2*id+1,m+1,r,x);
    st[id]=st[2*id]+st[2*id+1];
}

int get(int id,int l,int r,int u,int v)
{
    if (r<u||v  <l||st[id]==0)   return -1;
    if (l==r)   return l;
    int m=(l+r)/2;
    int res=-1;
   // if (u<=m)
    res=get(2*id,l,m,u,v);
    if (res!=-1)    return res;
   // if (m<v)
    res=get(2*id+1,m+1,r,u,v);
    return res;
}
void Bai()
{
    while (!pq.empty())
    {
        tri tmp=pq.top();
        pq.pop();
        int gt=tmp.first;
        auto [u,v]=tmp.second;
        if (gt>d[u][v]) continue;
        for (int i=0;i<4;i++)
        {
            int x=u+dr[i],y=v+dc[i];
            if (x==0||y==0||x==r+1||y==c+1) continue;
            if (d[x][y]>d[u][v]+1)
            {
                d[x][y]=d[u][v]+1;
                pq.push({d[x][y],{x,y}});
            }
        }
    }

    for (int i=1;i<=r;i++)
        for (int j=1;j<=c;j++)
            cnt[d[i][j]]++;

    build(1,0,inf-1);
    int ans=0;
    for (int i=1;i<=n;i++)
    {
        int l=a[i].first,r=a[i].second;
        int tmp=get(1,0,inf-1,l,r);
        if (tmp!=-1)
        {
            ans++;
            update(1,0,inf-1,tmp);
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
