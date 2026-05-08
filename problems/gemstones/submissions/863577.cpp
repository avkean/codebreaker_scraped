#include <iostream>
#include <vector>
//#include <tuple>
#include <algorithm>
//#include <map>
//#include <cassert>
//#include <unordered_map>
#include <stack>
#include <chrono>
#include <random>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
#define fi first
#define se second
//#pragma GCC optimize("O3,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using pii=pair<int, int>;
using ull=unsigned long long;

const int MN=1e6+13, MQ=5e5+13;
int N, Q, C[MN];
struct ti3 { int L, R, i; };
vector<ti3> qry; int ans[MQ];
int node[MN];

int dsu[MN];
inline int find(int x)
{
    if (dsu[x]==x) return x;
    else return dsu[x]=find(dsu[x]);
}
inline void unite(int x, int y)
{
    x=find(x); y=find(y);
    //if (x==y) assert(0);
    dsu[y]=x;
}

struct ch
{
    static ull r(ull x)
    {
        x+=0x9e3779b97f4a7c15;
        x=(x^(x>>30))*0xbf58476d1ce4e5b9;
        x=(x^(x>>27))*0x94d049bb133111eb;
        return x^(x>>31);
    }
    size_t operator()(ull x) const
    {
        static const ull FR=chrono::steady_clock::now().time_since_epoch().count();
        return r(x+FR);
    }
};

gp_hash_table<ull, int, ch> edges; int wgt[MN], par[MN], n=1;
struct edge { int to, nxt; } g[MN<<2]; int hd[MN], idx=0;
vector<pii> curqry[MN];
int dep[MN]; bool vis[MN];

inline ull chash(int u, int x) { return ull(ull(u)<<32)|(ull(x)); }
inline int add(int u, int x)
{
    if (wgt[u]==x) return par[u];
    ull key=chash(u, x);
    auto it=edges.find(key);
    if (it!=edges.end()) return it->second;
    int v=++n;
    edges.insert({key, v});
    g[++idx]={v, hd[u]}; hd[u]=idx;
    wgt[v]=x;
    par[v]=u;
    return v;
}
void dfs(int u)
{
    vis[u]=1;
    for (int i=hd[u]; i; i=g[i].nxt)
    {
        int v=g[i].to;
        //cerr<<u<<" TO "<<v<<endl;
        dep[v]=dep[u]+1;
        dfs(v);
        unite(u, v);
    }
    for (auto &q:curqry[u])
    {
        int v=q.fi, i=q.se;
        if (vis[v])
        {
            //cerr<<u<<" AND "<<v<<endl;
            ans[i]=dep[u]+dep[v]-dep[find(v)]*2;
        }
    }
}

void dnc(int l, int r, vector<ti3> &vec)
{
    //cerr<<"AT "<<l<<" TO "<<r<<endl;
    if (l==r)
    {
        for (ti3 &q:vec) ans[q.i]=1;
        return;
    }
    else if (l+1==r)
    {
        if (C[l]==C[r]) for (ti3 &q:vec) ans[q.i]=0;
        else for (ti3 &q:vec) ans[q.i]=2;
    }
    edges.clear();
    for (int i=1; i<=n; i++)
    {
        wgt[i]=par[i]=0;
        curqry[i].clear();
        hd[i]=0;
    }
    n=1; idx=0;
    int mid=(l+r)>>1;
    for (int i=mid; i>=l; i--)
    {
        if (i==mid) node[i]=add(1, C[i]);
        else node[i]=add(node[i+1], C[i]);
        //cerr<<i<<": "<<node[i]<<endl;
    }
    for (int i=mid+1; i<=r; i++)
    {
        if (i==mid+1) node[i]=add(1, C[i]);
        else node[i]=add(node[i-1], C[i]);
        //cerr<<i<<": "<<node[i]<<endl;
    }
    for (int i=1; i<=n; i++)
    {
        dsu[i]=i;
        vis[i]=0;
    }
    vector<ti3> lvec, rvec;
    lvec.reserve(vec.size());
    rvec.reserve(vec.size());
    for (ti3 &q:vec)
    {
        if (q.R<=mid) lvec.push_back(q);
        else if (q.L>mid) rvec.push_back(q);
        else
        {
            curqry[node[q.L]].push_back({node[q.R], q.i});
            curqry[node[q.R]].push_back({node[q.L], q.i});
        }
    }
    dfs(1);
    dnc(l, mid, lvec); dnc(mid+1, r, rvec);
}

int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>N>>Q;
    for (int i=1; i<=N; i++) cin>>C[i];
    qry.reserve(Q);
    for (int i=1; i<=Q; i++)
    {
        int L, R; cin>>L>>R;
        qry.push_back({L, R, i});
    }
    dnc(1, N, qry);
    for (int i=1; i<=Q; i++) cout<<ans[i]<<endl;
    return 0;
}