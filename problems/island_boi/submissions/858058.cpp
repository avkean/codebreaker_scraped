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
const int maxn=2e5+5;
int n,m;
vector <int> g[maxn];
pii a[maxn];
void Input()
{
    cin>>n>>m;
    for (int i=1;i<=n;i++)
        cin>>a[i].first,a[i].second=i;
    sort(a+1,a+n+1);
    for (int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
}

bool check[maxn];
ll par[maxn];
int findroot(int u)
{
    if (par[u]<=0)  return u;
    return par[u]=findroot(par[u]);
}

void Union(int u,int v)
{
    par[u]=par[v]-1;
    par[v]=u;
    return;
}


ll sum[maxn];
set<ll> s[maxn];
void Bai()
{
    string ans(n,'1');
    for (int i=1;i<=n;i++)
    {
        ll gt=a[i].first,u=a[i].second;
        check[u]=1;
        sum[u]+=gt;
        s[u].insert(u);
        for (int j=0;j<g[u].size();j++)
        {
            int v=g[u][j];
            if (check[v])
            {
                v=findroot(v);
                if (v!=u)
                {
                    sum[u]+=sum[v];
                    if (sum[v]<gt)
                    {
                        for (auto it=s[v].begin();it!=s[v].end();it++)
                            ans[(*it)-1]='0';
                    }
                    else
                    {
                        if ((int)s[u].size()<(int)s[v].size())  swap(s[u],s[v]);
                        for (auto it=s[v].begin();it!=s[v].end();it++)
                        {
                            s[u].insert(*it);
                        }
                    }

                    Union(u,v);
                }
            }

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
