#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
#include <set>
using namespace std;

const int MN=5e5+13, ML=22;
int N, K;
vector<int> G[MN], loc[MN];
int dep[MN], pre[MN], post[MN], idx;
int cnt[MN], dsu[MN], ans=-1;
set<int> ng[MN];

int find(int x)
{
    if (dsu[x]==x) return x;
    else return dsu[x]=find(dsu[x]);
}
bool unite(int x, int y)
{
    x=find(x); y=find(y);
    if (x==y) return 0;
    //cerr<<"UNITE "<<x<<' '<<y<<endl;
    dsu[y]=x;
    return 1;
}
namespace lca
{
    int anc[MN][ML];
    void dfs(int u, int p)
    {
        pre[u]=++idx; anc[u][0]=p;
        for (int i=1; i<ML; i++) anc[u][i]=anc[anc[u][i-1]][i-1];
        for (int v:G[u]) if (v!=p)
        {
            dep[v]=dep[u]+1;
            dfs(v, u);
        }
        post[u]=idx;
    }
    bool check(int u, int v) { return pre[u]<=pre[v] && pre[v]<=post[u]; }
    int qry(int u, int v)
    {
        if (dep[u]>dep[v]) swap(u, v);
        if (check(u, v)) return u;
        for (int i=ML-1; i>=0; i--) if (anc[u][i] && !check(anc[u][i], v)) u=anc[u][i];
        return anc[u][0];
    }
}
void get(int u, int p)
{
    for (int v:G[u]) if (v!=p)
    {
        get(v, u);
        cnt[u]+=cnt[v];
        //cerr<<v<<": "<<cnt[v]<<endl;
        if (cnt[v]>0) unite(u, v);
    }
}

int main()
{
    cin>>N>>K;
    for (int i=1; i<N; i++)
    {
        int U, V; cin>>U>>V;
        G[U].push_back(V);
        G[V].push_back(U);
    }
    lca::dfs(1, 0);
    for (int i=1; i<=N; i++)
    {
        int S; cin>>S;
        loc[S].push_back(i);
        dsu[i]=i;
    }
    for (int i=1; i<=K; i++)
    {
        sort(loc[i].begin(), loc[i].end(), [](int x, int y) { return pre[x]<pre[y]; });
        int rt=lca::qry(loc[i][0], loc[i][loc[i].size()-1]);
        //cerr<<"AT "<<i<<": "<<rt<<endl;
        for (int j:loc[i])
        {
            //cerr<<j<<" +1"<<endl;
            cnt[j]++;
        }
        cnt[rt]-=int(loc[i].size());
        //cerr<<rt<<' '<<-int(loc[i].size())<<endl<<endl;
        //cerr<<i<<": "<<rt<<endl;
    }
    get(1, 0);
    for (int i=1; i<=N; i++)
    {
        for (int j:G[i])
        {
            if (find(i)!=find(j))
            {
                ng[find(i)].insert(find(j));
            }
        }
    }
    for (int i=1; i<=N; i++)
    {
        if (ng[i].size()==1)
        {
            //cerr<<i<<endl;
            ans++;
        }
    }
    if (ans==-1) cout<<0<<endl;
    else
    {
        assert(ans>0);
        cout<<ans/2+1<<endl;
    }
    return 0;
}