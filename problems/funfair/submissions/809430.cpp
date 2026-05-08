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

const int N = 1e5+5;
vector<int> adj[N];
int n, ans[N], f[N];

void dfs1(int u, int p) {
  f[u] = 1;
  for (int v : adj[u]) {
    if (v == p) continue;
    dfs1(v, u);
    mxto(f[u], f[v]+1);
  }
}

void dfs2(int u, int p, int pc) {
  vector<int> children;
  for (int v : adj[u]) if (v != p) children.pb(v);
  int sz = children.size();
  vector<int> pre(sz), suf(sz);
  for (int i = 0; i < sz; ++i) {
    int v = children[i];
    pre[i] = f[v];
    if (i > 0) mxto(pre[i], pre[i-1]);
  }
  for (int i = sz-1; i >= 0; --i) {
    int v = children[i];
    suf[i] = f[v];
    if (i+1 < sz) mxto(suf[i], suf[i+1]);
  }
  ans[u] = max(f[u], pc+1);
  for (int i = 0; i < sz; ++i) {
    int v = children[i];
    int left = (i > 0 ? pre[i-1] : 0);
    int right = (i+1 < sz ? suf[i+1] : 0);
    int mo = max(left, right);
    dfs2(v, u, max(pc+1, mo+1));
  }
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  for (int i = 1; i < n; ++i) {
    int a, b;
    cin >> a >> b;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  dfs1(1, 0);
  dfs2(1, 0, 0);
  for (int i = 1; i <= n; ++i) cout << ans[i] << '\n';
}