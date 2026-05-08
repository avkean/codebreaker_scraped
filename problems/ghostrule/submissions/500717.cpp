#include <iostream>
#include <queue>
#include <vector>
#define int long long
using namespace std;

const int N=400013, L=22;
int n, x, k, m;
vector<int> s[N], src;
int g[N];

struct LCA
{
    int pre[N], post[N], idx=0;
    int anc[N][L], dep[N];
    
    LCA()
    {
        for (int i=0; i<n; i++) for (int j=0; j<L; j++) anc[i][j]=-1;
        dep[0]=0; dfs(0, 0);
    }
    void dfs(int u, int p)
    {
        pre[u]=idx++; anc[u][0]=p;
        for (int i=1; i<L; i++)
        {
            anc[u][i]=anc[anc[u][i-1]][i-1];
            if (anc[u][i]==-1) break;
        }
        for (auto v:s[u]) if (v!=p)
        {
            dep[v]=dep[u]+1;
            dfs(v, u);
        }
        post[u]=idx-1;
    }
    bool check(int u, int v)
    {
        return pre[u]<=pre[v] && post[v]<=post[u];
    }
    int qry_lca(int u, int v)
    {
        if (dep[u]>dep[v]) swap(u, v);
        if (check(u, v)) return u;
        for (int i=L-1; i>=0; i--) if (anc[u][i]!=-1 && !check(anc[u][i], v)) u=anc[u][i];
        return anc[u][0];
    }
    int qry_jump(int u, int v, int k)
    {
        int l=qry_lca(u, v);
        if (dep[u]-dep[l]<k) return get(v, dep[u]+dep[v]-2*dep[l]-k);
        else return get(u, k);
    }
    int qry(int u, int v)
    {
        int l=qry_lca(u, v);
        return dep[u]+dep[v]-2*dep[l];
    }
    int get(int u, int k)
    {
        for (int i=L-1; i>=0; i--)
        {
            if (k>=(1<<i))
            {
                u=anc[u][i];
                k-=(1<<i);
            }
        }
        return u;
    }
} *lca;
int find(int x)
{
    if (g[x]==x) return x;
    else return g[x]=find(g[x]);
}
bool unite(int x, int y)
{
    x=find(x); y=find(y);
    if (x==y) return 0;
    g[y]=x;
    return 1;
}
void bfs()
{
    int d[N]; for (int i=0; i<n; i++) d[i]=1e18;
    queue<int> q;
    
    for (auto i:src)
    {
        d[i]=0;
        q.push(i);
    }
    while (q.size())
    {
        int u=q.front(); q.pop();
        //cerr<<u+1<<": "<<d[u]<<endl;
        for (auto v:s[u]) if (d[v]==1e18)
        {
            d[v]=d[u]+1;
            q.push(v);
        }
    }
    for (int u=0; u<n; u++) for (auto v:s[u]) if (d[u]<=x && d[v]<=x) unite(u, v);
}

signed main()
{
    cin>>n>>x>>k>>m; //cerr<<x<<endl;
    int t=n;
    for (int i=0; i<n-1; i++)
    {
        int u, v; cin>>u>>v; u--; v--;
        s[u].push_back(t);
        s[t].push_back(v);
        s[v].push_back(t);
        s[t].push_back(u);
        t++;
    }
    n=t;
    for (int i=0; i<k; i++)
    {
        int x; cin>>x; x--;
        src.push_back(x);
    }
    
    for (int i=0; i<n; i++) g[i]=i;
    bfs();
    lca=new LCA();
    
    while (m--)
    {
        int u, v; cin>>u>>v; u--; v--;
        if (lca->qry(u, v)<=x*2) cout<<"YES"<<endl;
        else
        {
            //cerr<<u+1<<' '<<v+1<<": ";
            u=lca->qry_jump(u, v, x);
            v=lca->qry_jump(v, u, x);
            //cerr<<u+1<<' '<<v+1<<endl;
            if (find(u)==find(v)) cout<<"YES"<<endl;
            else cout<<"NO"<<endl;
        }
    }
    return 0;
}