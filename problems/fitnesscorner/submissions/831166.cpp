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

int n;
vector<vector<int>> adj;
vector<int> sz;
vector<char> ans;
vector<bool> blocked;
bool impossible = 0;

int dfs_size(int u, int p) {
  sz[u] = 1;
  for (int v : adj[u]) {
    if (v == p || blocked[v]) continue;
    sz[u] += dfs_size(v, u);
  }
  return sz[u];
}

int find_centroid(int u, int p, int tot) {
  for (int v : adj[u]) {
    if (v == p || blocked[v]) continue;
    if (sz[v] > tot/2) return find_centroid(v, u, tot);
  }
  return u;
}

void decompose(int start, int depth) {
  if (impossible) return;
  if (depth >= 26) {
    impossible = 1;
    return;
  }
  int tot = dfs_size(start, -1);
  int c = find_centroid(start, -1, tot);
  ans[c] = char('A' + depth);
  blocked[c] = 1;
  for (int v : adj[c]) if (!blocked[v]) {
    decompose(v, depth + 1);
    if (impossible) return;
  }
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  adj.assign(n+1, {});
  sz.assign(n+1, 0);
  ans.assign(n+1, '?');
  blocked.assign(n+1, 0);
  for (int i = 1; i < n; ++i) {
    int u, v;
    cin >> u >> v;
    adj[u].pb(v);
    adj[v].pb(u);
  }
  decompose(1, 0);
  if (impossible) cout << "Impossible";
  else for (int i = 1; i <= n; ++i) cout << ans[i] << ' ';
}