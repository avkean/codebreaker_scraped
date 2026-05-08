#include <iostream>
#include <queue>
#include <cassert>
#include <set>
#include <tuple>
#include <algorithm>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#define fi first
#define se second
using namespace std;
using ti3=tuple<int, int, int>;
using pii=pair<int, int>;

const int MN=2013, MP=2e5+13, ML=22;
const int dx[]={-1, 0, 0, 1};
const int dy[]={0, -1, 1, 0};
int H, W, P, Q;
char A[MN][MN];
pii loc[MP], d[MN][MN];
int dsu[MP];
vector<pii> g[MP];
vector<ti3> e;

int find(int x)
{
    if (dsu[x]==x) return x;
    else return dsu[x]=find(dsu[x]);
}
bool unite(int x, int y)
{
    x=find(x); y=find(y);
    if (x==y) return 0;
    dsu[y]=x;
    return 1;
}
void bfs()
{
    for (int i=1; i<=H; i++) for (int j=1; j<=W; j++) d[i][j]={1e9, 0};
    queue<pii> q;
    for (int i=1; i<=P; i++)
    {
        d[loc[i].fi][loc[i].se]={0, i};
        q.push(loc[i]);
    }
    while (q.size())
    {
        auto [x, y]=q.front(); q.pop();
        //cerr<<x<<' '<<y<<": "<<d[x][y].fi<<' '<<d[x][y].se<<endl;
        for (int i=0; i<4; i++)
        {
            int nx=x+dx[i], ny=y+dy[i];
            if (0>=nx  || nx>H || 0>=ny || ny>W || A[nx][ny]=='#') continue;
            //cerr<<"FOUND: "<<nx<<' '<<ny<<": "<<d[nx][ny].fi<<' '<<d[nx][ny].se<<endl;
            if (d[nx][ny]!=pii(1e9, 0))
            {
                if (d[x][y].se==d[nx][ny].se) continue;
                int u=min(d[x][y].se, d[nx][ny].se), v=max(d[x][y].se, d[nx][ny].se), w=d[x][y].fi+d[nx][ny].fi;
                e.push_back({w, u, v});
                //cerr<<d[x][y].se<<" TO "<<d[nx][ny].se<<": "<<d[x][y].fi+d[nx][ny].fi<<endl;
            }
            else
            {
                d[nx][ny]={d[x][y].fi+1, d[x][y].se};
                q.push({nx, ny});
            }
        }
    }
}
namespace lca
{
    int pre[MP], post[MP], idx=0;
    int anc[MP][ML], mx[MP][ML], dep[MP];
    void dfs(int u, int p)
    {
        pre[u]=++idx; anc[u][0]=p;
        for (int i=1; i<ML; i++)
        {
            anc[u][i]=anc[anc[u][i-1]][i-1];
            mx[u][i]=max(mx[u][i-1], mx[anc[u][i-1]][i-1]);
            //cerr<<"ANC: "<<u<<' '<<i<<": "<<anc[u][i]<<endl;
        }
        for (auto [v, w]:g[u]) if (v!=p)
        {
            dep[v]=dep[u]+1;
            mx[v][0]=w;
            //cerr<<"MX: "<<v<<' '<<0<<": "<<mx[v][0]<<endl;
            dfs(v, u);
        }
        post[u]=idx;
    }
    bool check(int u, int v) { return pre[u]<=pre[v] && post[v]<=post[u]; }
    int lca(int u, int v)
    {
        if (dep[u]>dep[v]) swap(u, v);
        if (check(u, v)) return u;
        for (int i=ML-1; i>=0; i--) if (anc[u][i] && !check(anc[u][i], v)) u=anc[u][i];
        return anc[u][0];
    }
    int qry(int u, int v)
    {
        int l=lca(u, v), z=0;
        //cerr<<u<<' '<<v<<": "<<l<<endl;
        int ku=dep[u]-dep[l];
        for (int i=ML-1; i>=0; i--)
        {
            if (ku>=(1<<i))
            {
                z=max(z, mx[u][i]);
                //cerr<<u<<" JUMPED TO ";
                u=anc[u][i];
                ku-=(1<<i);
                //cerr<<u<<endl;
            }
        }
        assert(u==l);
        int kv=dep[v]-dep[l];
        for (int i=ML-1; i>=0; i--)
        {
            if (kv>=(1<<i))
            {
                z=max(z, mx[v][i]);
                v=anc[v][i];
                kv-=(1<<i);
            }
        }
        assert(v==l);
        return z;
    }
}

int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>H>>W>>P>>Q;
    for (int i=1; i<=H; i++) for (int j=1; j<=W; j++) cin>>A[i][j];
    for (int i=1; i<=P; i++)
    {
        cin>>loc[i].fi>>loc[i].se;
        dsu[i]=i;
    }
    bfs();
    sort(e.begin(), e.end(), [](ti3 x, ti3 y) { return get<0>(x)<get<0>(y); });
    for (auto [w, u, v]:e)
    {
        //cerr<<w<<' '<<u<<' '<<v<<endl;
        if (unite(u, v))
        {
            g[u].push_back({v, w});
            g[v].push_back({u, w});
            //cerr<<u<<" TO "<<v<<": "<<w<<endl;
        }
    }
    for (int i=1; i<=P; i++) if (find(i)==i) lca::dfs(i, 0);
    for (int i=1; i<=Q; i++)
    {
        int S, T; cin>>S>>T;
        if (find(S)!=find(T)) cout<<-1<<endl;
        else cout<<lca::qry(S, T)<<endl;
    }
    return 0;
}