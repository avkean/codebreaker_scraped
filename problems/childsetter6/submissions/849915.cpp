#include <bits/stdc++.h>
using namespace std;
#define int long long
/*
	shots = [1,7], a = 2
  [2,3], [5,6]
  shots = [1 10], a = 2
  [2,3], [5,6], [8,9]
  [1,4]
*/

const int MOD = 998244353;

int n, m;
vector<vector<int>> adj;
vector<int> inDeg, a;

signed main()
{
  cin >> n >> m;
  adj.resize(n), inDeg.resize(n), a.resize(n);
  for (int i = 0; i < n; i++)
  {
    // X[i] <= X[a[i]]
    cin >> a[i], --a[i];
    inDeg[a[i]]++;
  }
  queue<int> q;
  for (int i = 0; i < n; i++)
  {
    if (inDeg[i] == 0)
    {
      q.push(i);
    }
  }
  vector<vector<int>> dp(n, vector<int>(m + 1, 1));
  while (!q.empty())
  {
    int i = q.front();
    q.pop();
    int ways = 0;
    for (int xai = 1; xai <= m; xai++)// let's try to all values for X[a[i]]
    {
      ways += dp[i][xai];
      ways %= MOD;
      dp[a[i]][xai] *= ways;
      dp[a[i]][xai] %= MOD;
    }
    inDeg[a[i]]--;
    if (inDeg[a[i]] == 0)
    {
      q.push(a[i]);
    }
  }
  vector<bool> visited(n);
  int total = 1;
  for (int i = 0; i < n; i++)
  {
    vector<int> cycle;
    if (inDeg[i] > 0 and visited[i] == false)
    {
      int start = i;
      while (!visited[start])
      {
        visited[start] = true;
        cycle.push_back(start);
        start = a[start];
      }
      int all_vals = 0;
      for (int j = 1; j <= m; j++)
      {
        int possible_vals = 1;
        for (int node:cycle)
        {
          possible_vals *= dp[node][j];
          possible_vals %= MOD;
        }
        all_vals += possible_vals;
        all_vals %= MOD;
      }
      total *= all_vals;
      total %= MOD;
    }
  }
  cout << total << endl;
}











