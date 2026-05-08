#include <bits/stdc++.h>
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

struct HopcroftKarp {
  int n, m;
  vector<vector<int>> adj;
  vector<int> dist, matchL, matchR;
  const int INF = 1e9;
  HopcroftKarp(int n, int m): n(n), m(m) {
    adj.assign(n, {});
    matchL.assign(n, -1);
    matchR.assign(m, -1);
    dist.resize(n);
  }
  void addEdge(int u, int v) {
    adj[u].pb(v);
  }
  bool bfs() {
    queue<int> q;
    int distNIL = INF;
    for (int i = 0; i < n; ++i) {
      if (matchL[i] == -1) {
        dist[i] = 0;
        q.push(i);
      } else dist[i] = INF;
    }
    while (!q.empty()) {
      int u = q.front(); q.pop();
      if (dist[u] >= distNIL) continue;
      for (int v : adj[u]) {
        int w = matchR[v];
        if (w == -1) distNIL = dist[u] + 1;
        else if (dist[w] == INF) {
          dist[w] = dist[u] + 1;
          q.push(w);
        }
      }
    }
    return distNIL != INF;
  }
  bool dfs(int u) {
    for (int v : adj[u]) {
      int w = matchR[v];
      if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
        matchL[u] = v;
        matchR[v] = u;
        return 1;
      }
    }
    dist[u] = INF;
    return 0;
  }
  int maxMatching() {
    int matching = 0;
    while (bfs()) {
      for (int i = 0; i < n; ++i)
        if (matchL[i] == -1 && dfs(i))
          matching++;
    }
    return matching;
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vector<string> grid(n);
  for (int i = 0; i < n; ++i) cin >> grid[i];
  vector<vector<int>> hid(n, vector<int>(m, -1));
  vector<vector<int>> vid(n, vector<int>(m, -1));
  int h = 0, v = 0;
  for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) {
    if (grid[i][j] == 'x' && (j == 0 || grid[i][j-1] == '.')) {
      int k = j;
      while (k < m && grid[i][k] == 'x') {
        hid[i][k] = h;
        k++;
      }
      h++;
    }
  }
  for (int j = 0; j < m; ++j) for (int i = 0; i < n; ++i) {
    if (grid[i][j] == 'x' && (i == 0 || grid[i-1][j] == '.')) {
      int k = i;
      while (k < n && grid[k][j] == 'x') {
        vid[k][j] = v;
        k++;
      }
      v++;
    }
  }
  HopcroftKarp hk(h, v);
  for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) if (grid[i][j] == 'x') hk.addEdge(hid[i][j], vid[i][j]);
  cout << hk.maxMatching();
}