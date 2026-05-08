#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int n,m,x,t;
  cin >> n >> m >> x >> t;
  vector<pair<int,pair<int,int>>> adj[n+1];
  for (int i = 0; i < m; i++)
  {
    int u,v,a,b;
    cin >> u >> v >> a >> b;
    adj[u].push_back({v,{a,b}});
  }
  int dp[10][n+1];
  for (int i = 0; i < 10; i++)
  {
    for (int j = 0; j <= n; j++)
    {
      dp[i][j]=LLONG_MIN;
    }
  }
  dp[0][1]=x;
  queue<pair<int,int>> q;
  q.push({1,0});
  while (!q.empty())
  {
    int node = q.front().first;
    int trades = q.front().second;
    q.pop();
    if (trades>=9) continue;
    for (auto a:adj[node])
    {
      int destination = a.first;
      int aa = a.second.first;
      int bb = a.second.second;
      int newpossible = dp[trades][node]*aa/bb;
      if (newpossible>dp[trades+1][destination])
      {
        dp[trades+1][destination]=newpossible;
        q.push({destination,trades+1});
      }
    }
  }
  int maxx = 0;
  for (int i = 0; i <= 9; i++)
  {
    maxx=max(maxx,(dp[i][t] * (10-i))/10);
  }
  cout<<maxx;
}