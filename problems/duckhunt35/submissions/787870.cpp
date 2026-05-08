#include <bits/stdc++.h>
using namespace std;

#define pb push_back

const int MAXN = 2e5+5;
const int MAXK = 3e5+5;

int n;
int q[MAXN], parent[MAXN], child_count[MAXN], c[MAXN], t[MAXK];
vector<int> adj[MAXN];
bitset<MAXN> dead, visited;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  for (int i = 0; i < n; ++i) {
    adj[i].clear();
    child_count[i] = visited[i] = dead[i] = 0;
  }
  for (int i = 1, u, v; i < n; ++i) {
    cin >> u >> v;
    u--; v--;
    adj[u].pb(v);
    adj[v].pb(u);
  }
  queue<int> bfs;
  bfs.push(0);
  parent[0] = -1;
  int idx = 0;
  while (!bfs.empty()) {
    int u = bfs.front(); bfs.pop();
    q[idx++] = u;
    for (int v : adj[u]) {
      if (v == parent[u]) continue;
      bfs.push(v);
      child_count[u]++;
      parent[v] = u;
    }
  }
  int bombs = 0;
  for (int i = n-1; i >= 0; --i) {
    int node = q[i];
    if (child_count[node] > 2 || dead[node]) {
      dead[node] = 1;
      if (parent[node] != -1) child_count[parent[node]]--;
      t[bombs++] = node;
      child_count[node] = 0;
    } else if (child_count[node] == 2) {
      if (parent[node] != -1) dead[parent[node]] = 1;
    } else {
      if (parent[node] != -1) c[parent[node]] = node;
    }
  }
  cout << bombs+n << '\n';
  for (int i = 0; i < bombs; ++i) cout << 2 << ' ' << t[i]+1 << '\n';
  for (int i = n-1; i >= 0; --i) {
    int u = q[i];
    if (visited[u]) continue;
    while (parent[u] != -1 && !dead[parent[u]] && !dead[u]) {
      cout << 1 << ' ' << u+1 << '\n';
      visited[u] = 1;
      u = parent[u];
    }
    cout << 1 << ' ' << u+1 << '\n';
    visited[u] = 1;
    if (child_count[u] != 2) continue;
    for (int v : adj[u]) if (!dead[v] && !visited[v]) u = v;
    while (child_count[u]) {
      cout << 1 << ' ' << u+1 << '\n';
      visited[u] = 1;
      u = c[u];
    }
    cout << 1 << ' ' << u+1 << '\n';
    visited[u] = 1;
  }
}