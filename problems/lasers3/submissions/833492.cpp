#include <iostream>
#include <stack>
#include <set>
#include <vector>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pli=pair<ll, int>;

const int MN=1e5+13;
int N, P[MN];
ll V[MN], G[MN], cost[MN], cnt[MN], sum[MN];
int rt, lg[MN], rg[MN];
ll dp1[MN], dp2[MN];
vector<int> g[MN];

void dfs1(int u)
{
    sum[u]=V[u];
    if (lg[u])
    {
        dfs1(lg[u]);
        sum[u]+=sum[lg[u]];
    }
    if (rg[u])
    {
        dfs1(rg[u]);
        sum[u]+=sum[rg[u]];
    }
}
void dfs2(int u, int cur)
{
    if (cost[u])
    {
        g[cur].push_back(u);
        cnt[u]=1;
        if (lg[u]) dfs2(lg[u], u);
        if (rg[u]) dfs2(rg[u], u);
    }
    else
    {
        cnt[cur]++;
        if (lg[u]) dfs2(lg[u], cur);
        if (rg[u]) dfs2(rg[u], cur);
    }
}
void dfs3(int u, multiset<pli> &ms)
{
    for (int v:g[u])
    {
        multiset<pli> ms2;
        dfs3(v, ms2);
        dp1[u]+=dp1[v];
        if (ms.size()<ms2.size()) swap(ms, ms2);
        for (pli x:ms2) ms.insert(x);
    }
    int tot=cnt[u];
    while (ms.size() && ms.rbegin()->fi>cost[u])
    {
        dp1[u]-=ms.rbegin()->fi*ms.rbegin()->se;
        tot+=ms.rbegin()->se;
        ms.erase(prev(ms.end()));
    }
    dp1[u]+=cost[u]*tot;
    ms.insert({cost[u], tot});
}
void dfs4(int u)
{
    dp2[u]=0;
    for (int v:g[u])
    {
        dfs4(v);
        dp2[u]+=dp2[v];
    }
    dp2[u]=max(dp2[u], max(0ll, dp1[u]));
}

int main()
{
    cin>>N;
    for (int i=1; i<=N; i++) cin>>P[i];
    for (int i=1; i<=N; i++) cin>>V[i];
    for (int i=1; i<=N; i++) cin>>G[i];
    stack<int> st;
    for (int i=1; i<=N; i++)
    {
        while (st.size() && P[st.top()]<P[i])
        {
            lg[i]=st.top();
            st.pop();
        }
        if (st.size()) rg[st.top()]=i;
        st.push(i);
    }
    while (st.size()>1) st.pop();
    int rt=st.top(); st.pop();
    for (int i=1; i<=N; i++)
    {
        if (rg[i])
        {
            cost[rg[i]]=G[i];
        }
    }
    dfs1(rt);
    if (lg[rt]) dfs2(lg[rt], rt);
    if (rg[rt]) dfs2(rg[rt], rt);
    multiset<pli> ms;
    for (int u:g[rt])
    {
        ms.clear();
        dfs3(u, ms);
    }
    for (int i=1; i<=N; i++)
    {
        if (cost[i])
        {
            dp1[i]=sum[i]-dp1[i];
        }
    }
    dfs4(rt);
    cout<<dp2[rt]<<endl;
    return 0;
}