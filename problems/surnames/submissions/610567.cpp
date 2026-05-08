#include <iostream>
#include <algorithm>
#include <bitset>
#include <cassert>
#include <chrono>
#include <cstring>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int, int>;
using pll=pair<ll, ll>;

const int MN=1e6+13, ML=22, B=316;
int n, m, k, a[MN];
vector<int> g[MN];
int seq[MN], pre[MN], post[MN], idx=0;
vector<pii> org1, org2;
vector<tuple<int, int, int>> qry;
bool vis[MN];
map<pii, int> ans;
int c[MN], cc[MN], scc[MN];

namespace lca
{
    int st[MN*2][ML], lg[MN*2];
    int pre[MN], dep[MN], idx=0;
    int f(int u, int v) { return dep[u]<dep[v]?u:v; }
    void dfs(int u, int p)
    {
        pre[u]=++idx; st[idx][0]=u;
        for (int v:g[u]) if (v!=p)
        {
            dep[v]=dep[u]+1;
            dfs(v, u);
            st[++idx][0]=u;
        }
    }
    void init()
    {
        dep[1]=0; dfs(1, 0);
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
}

void dfs(int u, int p)
{
    pre[u]=++idx; seq[idx]=u;
    for (int v:g[u]) if (v!=p) dfs(v, u);
    post[u]=++idx; seq[idx]=u;
}
void upd(int p)
{
    //cerr<<"UPDATING "<<p<<endl;
    if (vis[seq[p]])
    {
        cc[c[a[seq[p]]]]--;
        scc[c[a[seq[p]]]/B]--;
        c[a[seq[p]]]--;
        cc[c[a[seq[p]]]]++;
        scc[c[a[seq[p]]]/B]++;
    }
    else
    {
        cc[c[a[seq[p]]]]--;
        scc[c[a[seq[p]]]/B]--;
        c[a[seq[p]]]++;
        cc[c[a[seq[p]]]]++;
        scc[c[a[seq[p]]]/B]++;
    }
    vis[seq[p]]^=1;
}

void driver()
{
    cin>>n;
    for (int i=1; i<=n; i++) { cin>>a[i]; a[i]++; }
    for (int i=1; i<n; i++)
    {
        int u, v; cin>>u>>v; u++; v++;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    lca::init();
    for (int i=1; i<=n; i++) if (!vis[a[i]])
    {
        c[a[i]]=0;
        cc[c[a[i]]]++;
        scc[c[a[i]/B]]++;
        vis[a[i]]=1;
    }
    memset(vis, 0, sizeof(vis));
    cin>>m>>k;
    while (m--)
    {
        int u, v; cin>>u>>v;
        org1.push_back({u, v});
        org2.push_back({u+1, v+1});
        if (k)
        {
            u=(u+k)%n; v=(v+k)%n;
            org2.push_back({u+1, v+1});
        }
    }
    for (auto [u, v]:org2)
    {
        //cerr<<u<<' '<<v<<endl;
        if (pre[u]>pre[v]) swap(u, v);
        int l=lca::qry(u, v);
        if (l==u) qry.push_back({pre[u], pre[v], 0});
        else qry.push_back({post[u], pre[v], pre[l]});
    }
    sort(qry.begin(), qry.end(), [](tuple<int, int, int> x, tuple<int, int, int> y)
    {
        auto [xl, xr, xIOI]=x;
        auto [yl, yr, yIOI]=y;
        if (int(xl/B)!=int(yl/B)) return xl<yl;
        else if ((int(xl/B))&1) return xr<yr;
        else return xr>yr;
    });
    int st=1, te=0;
    for (auto [l, r, ext]:qry)
    {
        //cerr<<l<<' '<<r<<' '<<ext<<endl;
        while (st>l) upd(--st);
        while (te<r) upd(++te);
        while (st<l) upd(st++);
        while (te>r) upd(te--);
        if (ext) upd(ext);
        int p;
        for (int i=n/B; i>=0; i--) if (scc[i])
        {
            for (int j=min((i+1)*B-1, n); j>=i*B; j--) if (cc[j])
            {
                if (cc[j]==1) ans[{l, r}]=1;
                else ans[{l, r}]=0;
                break;
            }
            break;
        }
        if (ext) upd(ext);
    }
    int cur=0;
    for (auto [u, v]:org1)
    {
        if (cur==1) { u=(u+k)%n; v=(v+k)%n; }
        u++; v++;
        if (pre[u]>pre[v]) swap(u, v);
        int l=lca::qry(u, v);
        if (l==u) cur=ans[{pre[u], pre[v]}];
        else cur=ans[{post[u], pre[v]}];
        cout<<cur<<endl;
    }
}
int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
	int t=1; //cin>>t;
	while (t--) driver();
	return 0;
}