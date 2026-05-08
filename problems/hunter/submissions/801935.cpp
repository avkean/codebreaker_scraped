#include <bits/stdc++.h>
#include "hunter.h"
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

void hunter(int n, int m, int s, int d, vector<int> a, vector<int> b) {
  int total = m + 2 * n;
  vector<vector<int>> adj(total);
  for (int i = 0; i < total-1; ++i) {
    adj[a[i]].pb(b[i]);
    adj[b[i]].pb(a[i]);
  }
  vector<int> province1, province2;
  function<void(int, int)> dfs = [&](int u, int parent) {
    for (int v : adj[u]) {
      if (v != parent) dfs(v, u);
    }
    if (adj[u].size() == 1) {
      if (u < m + n) province1.pb(u);
      else province2.pb(u);
    }
  };
  dfs(0, -1);
  for (int i = 0; i < n; ++i) search_towns(province1[i], province2[i]);
}