#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n,m,s,d,b;
  cin >> n >> m >> s >> d >> b;
  vector<pair<int,int>> adj[n+1];
  bool destroyed[n+1];
  fill(destroyed,destroyed+n+1,false);
  for (int i = 0; i < m; i++)
  {
    int a,b,w;
    cin >> a >> b >> w;
    adj[a].push_back({b,w});
    adj[b].push_back({a,w});
  }
  pair<char,int> ops[d+b];
  int before[d+b];
  int cur = s;
  for (int i = 0; i < d + b; i++)
  {
    cin >> ops[i].first >> ops[i].second;
    before[i] = cur;
    if (ops[i].first == 'd')
    {
      destroyed[ops[i].second] = true;
    }
    if (ops[i].first=='b')
    {
      cur = ops[i].second;
    }
  }
  int dist[n+1][n+1];
  for (int i = 0; i <= n; i++)
  {
    for (int j = 0; j <= n; j++) dist[i][j]=1e18;
  }
  for (int i = 0; i <= n; i++)
  {
    if (!destroyed[i]) dist[i][i]=0;
  }
  for (int start = 1; start<=n; start++)
  {
    if (!destroyed[start])
    {
      for (auto [end,weight]:adj[start])
      {
        if (!destroyed[end])
        {
          dist[start][end]=min(dist[start][end],weight);
        }
      }
    }
  }
  for (int mid = 1; mid <= n; mid++)
  {
    for (int l = 1; l <= n; l++)
    {
      for (int r = 1; r <= n; r++)
      {
        if (l==r||r==mid||mid==l||destroyed[l]||destroyed[r]||destroyed[mid]) continue;
        dist[l][r]=min(dist[l][r],dist[l][mid]+dist[mid][r]);
      }
    }
  }
  vector<int> ans;
  for (int i = d+b-1; i >= 0; i--)
  {
    char type = ops[i].first;
    int node = ops[i].second;
    if (type=='d')
    {
      destroyed[node]=false;
      dist[node][node]=0;
      for (int l = 1; l <= n; l++) {          // Loop 1: all nodes
		if (!destroyed[l]) {
			for (auto [v, weight] : adj[node]) {   // Loop 2: neighbors
				if (!destroyed[v]) {
					dist[l][node] = min(dist[l][node], dist[l][v] + weight);
					dist[node][l] = dist[l][node];
				}
			}
		}
	}

      for (int l = 1; l <= n; l++)
      {
        for (int r = 1; r <= n; r++)
        {
          if (!destroyed[l]&&!destroyed[r])
          {
            dist[l][r]=min(dist[l][r],dist[l][node]+dist[node][r]);
          }
        }
      }
    }
    else
    {
      int from = before[i];
      if (dist[from][node]>1e16) ans.push_back(-1);
      else ans.push_back(dist[from][node]);
    }
  }
  reverse(ans.begin(),ans.end());
  for (int i:ans) cout<<i<<endl;
}