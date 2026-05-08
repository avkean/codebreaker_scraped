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

const int maxn=1e5+5;
int n,Q;
int id[maxn];
vector <int> g[maxn];


struct query
{
    int u,v,id;
};
vector <query> q[maxn];
void Input()
{
    cin>>n>>Q;
    for (int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i=1,x;i<=n;i++)
    {
        cin>>x;
        id[x]=i;
    }

    for (int i=1;i<=Q;i++)
    {
        int u,v,x;
        cin>>u>>v>>x;
        q[x].push_back({u,v,i});
    }
}

int ans[maxn];
bool check[maxn];
set <int> s[maxn];
void DFS(int u)
{
    s[u].insert(id[u]);
    for (int i=0;i<g[u].size();i++)
    {
        int v=g[u][i];
        if (!check[v])
        {
            check[v]=1;
            DFS(v);
            if ((int)s[u].size()<(int)s[v].size())  swap(s[u],s[v]);
            for (auto it=s[v].begin();it!=s[v].end();it++)
                s[u].insert(*it);
        }
    }
    for (int j=0;j<q[u].size();j++)
    {
        int l=q[u][j].u,r=q[u][j].v,ID=q[u][j].id;
        auto it=s[u].lower_bound(l);
        if (it!=s[u].end()&&*it<=r) ans[ID]=1;
    }
}

string st[2]={"NO","YES"};
void Bai()
{
    check[1]=1;
    DFS(1);
    for (int i=1;i<=Q;i++)
        cout<<st[ans[i]]<<"\n";
}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
