#include <bits/stdc++.h>
using namespace std;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define srtvc(a) sort(all(a))
#define bcsrtvc(a) sort(all(a), greater<__typeof__(a[0])>())
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define pq priority_queue
#define pii pair<int, int>
#define vc vector
#define dq deque
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

vc<int> adj[200000];
int p[200000][18], depth[200000], dp[200000], pa[200000];

int root(int x) {
  if (pa[x] == x) return x;
  return pa[x] = root(pa[x]);
}

void merge(int x, int y) {
  x = root(x);
  y = root(y);
  if (x == y) return;
  if (x > y) swap(x, y);
  pa[x] = y;
}

void dfs(int x, int par, int d) {
  depth[x] = d;
  p[x][0] = par;
  rep(i, 1, 18) {
    if (p[x][i-1] == -1) break;
    p[x][i] = p[p[x][i-1]][i-1];
  }
  for (int i : adj[x]) if (i != par) dfs(i, x, d+1);
}

int lca(int x, int y) {
  if (depth[x] < depth[y]) swap(x, y);
  int diff = depth[x] - depth[y];
  rep(i, 0, 18) if (diff & (1 << i)) x = p[x][i];
  if (x == y) return x;
  rep(i, 17, -1) if (p[x][i] != p[y][i]) {
    x = p[x][i];
    y = p[y][i];
  }
  return p[x][0];
}

int dist(int x, int y) {
  return depth[x] + depth[y] - 2 * depth[lca(x, y)];
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, x, y;
  cin >> n;
  int p[n];
  rep(i, 0, n) cin >> p[i], p[i]--;
  rep(i, 1, n) {
    cin >> x >> y;
    x--; y--;
    adj[p[x]].pb(p[y]);
    adj[p[y]].pb(p[x]);
  }
  rep(i, 0, n) pa[i] = i;
  dfs(0, -1, 0);
  rep(i, 0, n) {
    for (int j : adj[i]) if (j < i) {
      int rt = root(j);
      mxto(dp[i], dp[rt]+dist(rt, i));
      merge(i, j);
    }
  }
  cout << dp[n-1];
}