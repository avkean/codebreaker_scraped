#include <iostream>
#include <vector>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
using ll=long long;
using pii=pair<ll, ll>;

const int MN=4e5+13, ML=22;
int n, m;
vector<pii> g[MN];
bool a[MN];
int seq[MN], pre[MN], post[MN], idx=0;
ll cnt[MN], wgt[MN]={0};

namespace lca
{
    int st[MN*2][ML], lg[MN*2];
    int pre[MN], dep[MN]={0}, idx=0;
    ll dist[MN]={0};
    int f(int u, int v) { return dep[u]<dep[v]?u:v; }
    void dfs(int u, int p)
    {
        pre[u]=++idx; st[idx][0]=u;
        for (auto [v, w]:g[u]) if (v!=p)
        {
            dep[v]=dep[u]+1;
            dist[v]=dist[u]+w;
            dfs(v, u);
            st[++idx][0]=u;
        }
    }
    void init()
    {
        dfs(1, 0);
        for (int i=2; i<=idx; i++) lg[i]=lg[i>>1]+1;
        for (int j=1; (1<<j)<=idx; j++)
        {
            for (int i=1; i+(1<<j)-1<=idx; i++)
            {
                st[i][j]=f(st[i][j-1], st[i+(1<<(j-1))][j-1]);
            }
        }
    }
    int qry(int u, int v)
    {
        int l=pre[u], r=pre[v];
        if (l>r) swap(l, r);
        int t=lg[r-l+1];
        return f(st[l][t], st[r-(1<<t)+1][t]);
    }
    ll qrydist(int u, int v)
    {
        int l=qry(u, v);
        return dist[u]+dist[v]-dist[l]*2;
    }
}
namespace seg
{
    int st[MN], te[MN], mid[MN];
    ll v[MN], lz[MN], swgt[MN];
    void build(int u, int l, int r)
    {
        st[u]=l; te[u]=r; mid[u]=(st[u]+te[u])/2;
        lz[u]=0;
        if (st[u]==te[u])
        {
            v[u]=cnt[seq[st[u]]]*wgt[seq[st[u]]];
            //cerr<<seq[st[u]]<<": "<<v[u]<<endl;
            swgt[u]=wgt[seq[st[u]]];
        }
        else
        {
            build(u*2, st[u], mid[u]);
            build(u*2+1, mid[u]+1, te[u]);
            v[u]=v[u*2]+v[u*2+1];
            swgt[u]=swgt[u*2]+swgt[u*2+1];
        }
    }
    void prop(int u)
    {
        if (lz[u]==0) return;
        v[u*2]+=lz[u]*swgt[u*2];
        lz[u*2]+=lz[u];
        v[u*2+1]+=lz[u]*swgt[u*2+1];
        lz[u*2+1]+=lz[u];
        lz[u]=0;
    }
    void upd(int u, int l, int r, ll x)
    {
        //cerr<<"UPD "<<st[u]<<' '<<te[u]<<' '<<l<<' '<<r<<": "<<x<<endl;
        if (l==st[u] && r==te[u])
        {
            v[u]+=x*swgt[u];
            lz[u]+=x;
            //cerr<<"UPDATED "<<seq[st[u]]<<": "<<v[u]<<endl;
            return;
        }
        prop(u);
        if (l<=mid[u]) upd(u*2, l, min(r, mid[u]), x);
        if (r>mid[u]) upd(u*2+1, max(mid[u]+1, l), r, x);
        v[u]=v[u*2]+v[u*2+1];
    }
    ll qry(int u, int l, int r)
    {
        if (l==st[u] && r==te[u]) return v[u];
        prop(u);
        ll z=0;
        if (l<=mid[u]) z+=qry(u*2, l, min(r, mid[u]));
        if (r>mid[u]) z+=qry(u*2+1, max(mid[u]+1, l), r);
        return z;
    }
}
namespace hld
{
    int dep[MN]={0}, p[MN]={0}, sz[MN];
    int hv[MN]={0}, hd[MN];
    void dfs_sz(int u)
    {
        sz[u]=1; cnt[u]=a[u];
        for (auto [v, w]:g[u]) if (v!=p[u])
        {
            dep[v]=dep[u]+1; p[v]=u; wgt[v]=w;
            dfs_sz(v);
            cnt[u]+=cnt[v];
            if (!hv[u] || sz[hv[u]]<sz[v]) hv[u]=v;
            sz[u]+=sz[v];
        }
    }
    void dfs_hl(int u, int head)
    {
        pre[u]=++idx; seq[idx]=u;
        hd[u]=head;
        if (hv[u]) dfs_hl(hv[u], head);
        for (auto [v, w]:g[u]) if (v!=p[u] && v!=hv[u]) dfs_hl(v, v);
        post[u]=idx;
    }
    void upd(int u, int v, ll x)
    {
        while (hd[u]!=hd[v])
        {
            if (dep[hd[u]]<dep[hd[v]]) swap(u, v);
            seg::upd(1, pre[hd[u]], pre[u], x);
            u=p[hd[u]];
        }
        if (dep[u]>dep[v]) swap(u, v);
        seg::upd(1, pre[u], pre[v], x);
    }
    ll qry(int u, int v)
    {
        ll z=0;
        while (hd[u]!=hd[v])
        {
            if (dep[hd[u]]<dep[hd[v]]) swap(u, v);
            z+=seg::qry(1, pre[hd[u]], pre[u]);
            u=p[hd[u]];
        }
        if (dep[u]>dep[v]) swap(u, v);
        return z+seg::qry(1, pre[u], pre[v]);
    }
    void init()
    {
        dfs_sz(1);
        dfs_hl(1, 1);
    }
}
namespace cd
{
    int ctp[MN], sz[MN];
    bool vis[MN]={0};
    ll sum[MN]={0}, ts[MN]={0}, cnt[MN]={0};
    void dfs_sz(int u, int p)
    {
        sz[u]=1;
        for (auto [v, w]:g[u]) if (v!=p && !vis[v])
        {
            dfs_sz(v, u);
            sz[u]+=sz[v];
        }
    }
    int dfs_get(int u, int p, const int tot)
    {
        for (auto [v, w]:g[u]) if (v!=p && !vis[v] && sz[v]>tot/2) return dfs_get(v, u, tot);
        return u;
    }
    void init(int u, int p)
    {
        dfs_sz(u, 0);
        int cent=dfs_get(u, 0, sz[u]);
        vis[cent]=1; ctp[cent]=p;
        //cerr<<p<<" TO "<<cent<<endl;
        for (auto [v, w]:g[cent]) if (!vis[v]) init(v, cent);
    }
    void upd(int u, ll x)
    {
        int v=u;
        while (v)
        {
            sum[v]+=lca::qrydist(v, u)*x;
            if (ctp[v]) ts[v]+=lca::qrydist(ctp[v], u)*x;
            cnt[v]+=x;
            v=ctp[v];
        }
    }
    ll qry(int u)
    {
        ll z=sum[u];
        int v=u;
        while (ctp[v])
        {
            z+=sum[ctp[v]]-ts[v];
            z+=(cnt[ctp[v]]-cnt[v])*lca::qrydist(ctp[v], u);
            v=ctp[v];
        }
        return z;
    }
}

int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    for (int i=1; i<n; i++)
    {
        int u, v; ll w; cin>>u>>v>>w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    for (int i=1; i<=n; i++) cin>>a[i];
    lca::init();
    hld::init();
    seg::build(1, 1, n);
    cd::init(1, 0);
    for (int i=1; i<=n; i++) if (a[i]) cd::upd(i, 1);
    while (m--)
    {
        int t; cin>>t;
        if (t==1)
        {
            int u; cin>>u;
            if (a[u]==0)
            {
                hld::upd(1, u, 1);
                cd::upd(u, 1);
            }
            else
            {
                hld::upd(1, u, -1);
                cd::upd(u, -1);
            }
            a[u]^=1;
        }
        else
        {
            //for (int i=1; i<=n; i++) cerr<<i<<": "<<cd::sum[i]<<' '<<cd::ts[i]<<' '<<cd::cnt[i]<<endl;
            int u, v; cin>>u>>v;
            int l=lca::qry(u, v);
            ll ans=cd::qry(l)-hld::qry(u, v)+seg::qry(1, pre[l], pre[l]);
            //cerr<<cd::qry(l)<<endl;
            //cerr<<hld::qry(u, v)<<endl;
            //cerr<<seg::qry(1, pre[l], pre[l])<<endl;
            cout<<ans<<endl;
        }
    }
}