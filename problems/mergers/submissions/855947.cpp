#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef pair<int,int> pii;
int n,k;
const int maxn=5e5+5;
vector <int> g[maxn];
int s[maxn],st[maxn];
void Input()
{
    cin>>n>>k;
    for (int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i=1;i<=n;i++)
    {
        cin>>st[i];
        s[st[i]]++;
    }
}

map <int,int> m[maxn];
bool check[maxn],valid[maxn];
int cnt[maxn],d[maxn],child[maxn],rec[maxn];
int ans=0;
void DFS(int u)
{

    for (int i=0;i<g[u].size();i++)
    {
        int v=g[u][i];
        if (!check[v])
        {
            check[v]=1;
            DFS(v);
            child[u]+=child[v];
            d[u]=max(d[u],d[v]);
            if ((int)m[u].size()<(int)m[v].size())  swap(m[u],m[v]),cnt[u]=cnt[v];
            for (auto it=m[v].begin();it!=m[v].end();it++)
            {
                m[u][it->first]+=it->second;
                if (m[u][it->first]==s[it->first])
                    cnt[u]++;
            }
        }
    }
    m[u][st[u]]++;
    if (s[st[u]]==m[u][st[u]])
        cnt[u]++;
   // cout<<u<<" "<<cnt[u]<<" "<<m[u].size()<<"\n";
    if (cnt[u]==m[u].size())
        valid[u]=1,d[u]++,rec[u]=child[u],child[u]=1;


}


void Bai()
{
    check[1]=1;
    DFS(1);
    for (int i=2;i<=n;i++)
    {
      //  if (valid[i])   cout<<child[i];
        if (valid[i]==1&&d[i]==1)
            ans++;
    }
 //   for (int i=1;i<=n;i++)  cout<<child[i]<<" ";
   // cout<<"\n";
    if (rec[1]==1)    ans++;
    cout<<(ans+1)/2;
}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
