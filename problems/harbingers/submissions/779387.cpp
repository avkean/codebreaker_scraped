#include <iostream>
#include <vector>
#include <cassert>
#include <set>
using namespace std;
using ll=long long;
using pil=pair<int, ll>;

const int MN=1e5+13, ML=22;
int N;
vector<pil> G[MN];
ll S[MN], V[MN];
ll d[MN], dp[MN];
int rt[MN];

struct line
{
    ll a=0, b=1e18;
    ll operator()(ll x) { return a*x+b; }
    bool operator==(line x) { return a==x.a && b==x.b; }
};
namespace seg
{
    const ll eps=0;
    ll st[MN<<5], te[MN<<5], mid[MN<<5];
    line ans[MN<<5];
    int lp[MN<<5], rp[MN<<5], idx=0;
    int build(ll l, ll r)
    {
        int u=++idx;
        st[u]=l; te[u]=r; mid[u]=(st[u]+te[u])>>1;
        return u;
    }
    void build(int u)
    {
        if (!lp[u]) lp[u]=build(st[u], mid[u]);
        if (!rp[u]) rp[u]=build(mid[u]+1, te[u]);
    }
    int clone(int u)
    {
        int v=++idx;
        st[v]=st[u]; te[v]=te[u]; mid[v]=mid[u];
        ans[v]=ans[u]; lp[v]=lp[u]; rp[v]=rp[u];
        return v;
    }
    int ins(int o, line x)
    {
        int u=clone(o);
        bool bl=x(st[u])<ans[u](st[u]), bm=x(mid[u])<ans[u](mid[u]), br=x(te[u])<ans[u](te[u]);
        if (bm) swap(x, ans[u]);
        if (te[u]-st[u]<=eps || x==ans[u] || bl==br) return u;
        build(u);
        if (bl!=bm) lp[u]=ins(lp[u], x);
        else rp[u]=ins(rp[u], x);
        return u;
    }
    ll qry(int u, ll x)
    {
        if (st[u]==te[u] || !lp[u]) return ans[u](x);
        build(u);
        if (x<=mid[u]) return min(ans[u](x), qry(lp[u], x));
        else return min(ans[u](x), qry(rp[u], x));
    }
}

void dfs(int u, int p)
{
    dp[u]=seg::qry(rt[p], V[u])+V[u]*d[u]+S[u];
    if (u==1) dp[u]=0;
    rt[u]=seg::ins(rt[p], {-d[u], dp[u]});
    for (auto [v, w]:G[u]) if (v!=p)
    {
        d[v]=d[u]+w;
        dfs(v, u);
    }
}

int main()
{
    cin>>N;
    for (int i=1; i<N; i++)
    {
        int U, V; ll W; cin>>U>>V>>W;
        G[U].push_back({V, W});
        G[V].push_back({U, W});
    }
    for (int i=2; i<=N; i++) cin>>S[i]>>V[i];
    rt[0]=seg::build(1, 1e9);
    //cerr<<"HERE"<<endl;
    dfs(1, 0);
    for (int i=2; i<=N; i++) cout<<dp[i]<<' '; cout<<endl;
    return 0;
}