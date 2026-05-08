#include <bits/stdc++.h>
#include "worldmap.h"
using namespace std;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

vector<vector<int>> create_map(int N, int M, vector<int> A, vector<int> B) {
  int K = 2*N;
  vector<vector<int>> ans(K, vector<int>(K, 0));
  vector<vector<int>> adj(N+1);
  for (int i = 0; i < M; ++i) {
    int u = A[i], v = B[i];
    adj[u].pb(v);
    adj[v].pb(u);
  }
  auto fill_diag = [&](int d, int v) {
    for (int x = 0; x < K; ++x) {
      int y = d-x;
      if (0 <= y && y < K) ans[x][y] = v;
    }
  };
  vector<int> vis(N+1, 0);
  int timer = 0, glob_diag = 0;
  function<void(int)> dfs = [&](int v) {
    vis[v] = ++timer;
    int diag = glob_diag + 1;
    glob_diag += 3;
    fill_diag(diag-1, v);
    fill_diag(diag, v);
    fill_diag(diag+1, v);
    int x = max(0, diag-K+1);
    for (int w : adj[v]) {
      if (!vis[w]) {
        dfs(w);
        fill_diag(glob_diag, v);
        glob_diag++;
      } else if (vis[w] < vis[v]) {
        if (0 <= diag-x && diag-x < 2*K && 0 <= x && x < K && 0 <= diag-x && diag-x < K) ans[x][diag-x] = w;
        x++;
      }
    }
  };
  dfs(1);
  while (glob_diag < 4*N) {
    fill_diag(glob_diag, 1);
    glob_diag++;
  }
  for (int i = 0; i < K; ++i) for (int j = 0; j < K; ++j) if (ans[i][j] == 0) ans[i][j] = 1;
  return ans;
}