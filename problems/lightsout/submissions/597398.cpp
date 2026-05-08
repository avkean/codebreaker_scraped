#include "lightsout.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <set>
#include <cassert>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<ll, ll>;

const int MN=1e5+13;
int n;
vector<int> g[MN];
ll dp[MN][2][2];
set<int> prv[MN][2][2];

void dfs_dp(int u, int p)
{
    if (g[u].size()==1 && p!=0)
    {
        dp[u][0][0]=0; prv[u][0][0].clear();
        dp[u][0][1]=1e12; prv[u][0][1].clear();
        dp[u][1][0]=1e12; prv[u][1][0].clear();
        dp[u][1][1]=1; prv[u][1][1].clear();
        return;
    }
    for (int v:g[u]) if (v!=p) dfs_dp(v, u);
    priority_queue<pii, vector<pii>, greater<pii>> q; ll s;
    
    while (q.size()) q.pop();
    s=0;
    for (int v:g[u]) if (v!=p)
    {
        s+=dp[v][1][0];
        q.push({dp[v][1][1]-dp[v][1][0], v});
    }
    prv[u][0][0].clear();
    dp[u][0][0]=s;
    while (q.size()>=2)
    {
        s+=q.top().fi; int v1=q.top().se; q.pop();
        s+=q.top().fi; int v2=q.top().se; q.pop();
        if (s<dp[u][0][0])
        {
            prv[u][0][0].insert(v1);
            prv[u][0][0].insert(v2);
        }
        dp[u][0][0]=min(dp[u][0][0], s);
    }
    
    while (q.size()) q.pop();
    s=0;
    for (int v:g[u]) if (v!=p)
    {
        s+=dp[v][0][0];
        q.push({dp[v][0][1]-dp[v][0][0], v});
    }
    prv[u][0][1].clear();
    s+=q.top().fi;
    dp[u][0][1]=s; prv[u][0][1].insert(q.top().se); q.pop();
    while (q.size()>=2)
    {
        s+=q.top().fi; int v1=q.top().se; q.pop();
        s+=q.top().fi; int v2=q.top().se; q.pop();
        if (s<dp[u][0][1])
        {
            prv[u][0][1].insert(v1);
            prv[u][0][1].insert(v2);
        }
        dp[u][0][1]=min(dp[u][0][1], s);
    }
    dp[u][0][1]++;
	
    while (q.size()) q.pop();
    s=0;
    for (int v:g[u]) if (v!=p)
    {
        s+=dp[v][1][0];
        q.push({dp[v][1][1]-dp[v][1][0], v});
    }
    prv[u][1][0].clear();
    s+=q.top().fi;
    dp[u][1][0]=s; prv[u][1][0].insert(q.top().se); q.pop();
    while (q.size()>=2)
    {
        s+=q.top().fi; int v1=q.top().se; q.pop();
        s+=q.top().fi; int v2=q.top().se; q.pop();
        if (s<dp[u][1][0])
        {
            prv[u][1][0].insert(v1);
            prv[u][1][0].insert(v2);
        }
        dp[u][1][0]=min(dp[u][1][0], s);
    }
    
    while (q.size()) q.pop();
    s=0;
    for (int v:g[u]) if (v!=p)
    {
        s+=dp[v][0][0];
        q.push({dp[v][0][1]-dp[v][0][0], v});
    }
    prv[u][1][1].clear();
    dp[u][1][1]=s;
    while (q.size()>=2)
    {
        s+=q.top().fi; int v1=q.top().se; q.pop();
        s+=q.top().fi; int v2=q.top().se; q.pop();
        if (s<dp[u][1][1])
        {
            prv[u][1][1].insert(v1);
            prv[u][1][1].insert(v2);
        }
        dp[u][1][1]=min(dp[u][1][1], s);
    }
    dp[u][1][1]++;
}
void dfs_cons(int u, int x, int y, int p)
{
    if (y==1) flip(u-1);
    if (x==0 && y==0)
    {
        for (int v:g[u]) if (v!=p)
        {
            if (prv[u][x][y].count(v)) dfs_cons(v, 1, 1, u);
            else dfs_cons(v, 1, 0, u);
        }
    }
    else if (x==0 && y==1)
    {
        for (int v:g[u]) if (v!=p)
        {
            if (prv[u][x][y].count(v)) dfs_cons(v, 0, 1, u);
            else dfs_cons(v, 0, 0, u);
        }
    }
    else if (x==1 && y==0)
    {
        for (int v:g[u]) if (v!=p)
        {
            if (prv[u][x][y].count(v)) dfs_cons(v, 1, 1, u);
            else dfs_cons(v, 1, 0, u);
        }
    }
    else if (x==1 && y==1)
    {
        for (int v:g[u]) if (v!=p)
        {
            if (prv[u][x][y].count(v)) dfs_cons(v, 0, 1, u);
            else dfs_cons(v, 0, 0, u);
        }
    }
}
int lightsout(int N, int* A, int* B)
{
    n=N;
    for (int i=1; i<=n; i++) g[i].clear();
    for (int i=0; i<n-1; i++)
    {
        int u=A[i]+1, v=B[i]+1;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs_dp(1, 0);
    assert(int(min(dp[1][1][0], dp[1][1][1]))>0);
    if (dp[1][1][0]<dp[1][1][1]) dfs_cons(1, 1, 0, 0);
    else dfs_cons(1, 1, 1, 0);
    return min(dp[1][1][0], dp[1][1][1]);
}