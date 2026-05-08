#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
int n,e,x,y;
const int maxn=1e5+5,maxe=5e5+5;
typedef pair<ll,ll> pii;
vector <pii> g[maxn];
pii p[maxn];
void Input()
{
    cin>>n>>e;
    for (int i=0;i<n;i++)   cin>>p[i].second;
    cin>>x>>y;
    for (int i=1;i<=e;i++)
    {
        ll u,v,w;
        cin>>u>>v>>w;
        g[v].push_back({u,w});
    }

}

const ll inf=1e17;
priority_queue <pii,vector<pii>,greater<pii>> pq;
void dijkstra(ll d[],int s)
{
    for (int i=0;i<n;i++) d[i]=inf;
    d[s]=0;
    pq.push({0,s});
    while (!pq.empty())
    {
        ll gt=pq.top().first,u=pq.top().second;
        pq.pop();
        if (gt>d[u]) continue;
        for (int i=0;i<g[u].size();i++)
        {
            auto [v,w]=g[u][i];
            if (d[v]>d[u]+w)
            {
                d[v]=d[u]+w;
                pq.push({d[v],v});
            }
        }
    }
}

ll d0[maxn],dx[maxn];
void Bai()
{
    dijkstra(d0,0);
    dijkstra(dx,x);
    for (int i=0;i<n;i++)
    {
        if (dx[i]==1e17)
            p[i].first=0;
        else
            p[i].first=d0[i]-dx[i]-d0[y];
    }

    sort (p,p+n,greater<pii>());
    for (int i=1;i<n;i++)
        p[i].second+=p[i-1].second;
    ll ans=0;
    for (int i=0;i<n;i++)
        ans=max(ans,p[i].first*p[i].second);
    cout<<ans;

}

int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
