//credit to bribritt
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

const int MOD = 1e9+7;

using T = tuple<int, int, int>;

T merge(const T &X, const T &Y, char op) {
  auto [a, b, c] = X;
  auto [d, e, f] = Y;
  if (a == -2) return Y;
  if (d == -2) return X;
  if (op == '+') {
    if (a != -1 && d != -1)
      return {a, (0ll + b + c + d + e) % MOD, f};
    if (a != -1)
      return {a, (b + c) % MOD, e};
    if (d != -1)
      return {b, (d + e) % MOD, f};
    return {b, 0, e};
  }
  if (op == '-') {
    if (a != -1 && d != -1)
      return {a, (0ll + b + c - d + e + MOD) % MOD, f};
    if (a != -1)
      return {a, (b + c) % MOD, (MOD - e) % MOD};
    if (d != -1)
      return {b, (e - d + MOD) % MOD, f};
    return {b, 0, (MOD - e) % MOD};
  }
  if (a != -1 && d != -1)
    return {a, (1LL * c * d % MOD + b + e) % MOD, f};
  if (a != -1)
    return {a, b, (1LL * c * e) % MOD};
  if (d != -1)
    return {(1LL * b * d) % MOD, e, f};
  return {-1, (1LL * b * e) % MOD, -1};
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q;
  cin >> n >> q;
  vector<T> value(n);
  for (int i = 0; i < n; ++i) {
    int v;
    cin >> v;
    value[i] = {-1, v % MOD, -1};
  }
  vector<vector<pair<int, char>>> adj(n);
  for (int i = 1; i < n; ++i) {
    int u, v;
    char c;
    cin >> u >> v >> c;
    u--; v--;
    adj[u].pb({v, c});
    adj[v].pb({u, c});
  }
  vector<int> parent(n), jump(n), depth(n);
  vector<char> lastOp(n), jumpOp(n);
  vector<T> jumpUp(n, {-2, -2, -2});
  vector<T> jumpDown(n, {-2, -2, -2});
  function<void(int, int)> dfs = [&](int u, int p) {
    for (auto [v, c] : adj[u]) {
      if (v == p) continue;
      parent[v] = u;
      depth[v] = depth[u] + 1;
      lastOp[v] = c;
      if (depth[u] + depth[jump[jump[u]]] == 2 * depth[jump[u]]) {
        jump[v] = jump[jump[u]];
        jumpOp[v] = (jump[u] == u ? c : jumpOp[jump[u]]);
        jumpUp[v] = merge(merge(value[v], jumpUp[u], c), jumpUp[jump[u]], jumpOp[u]);
        jumpDown[v] = merge(jumpDown[jump[u]], merge(jumpDown[u], value[v], c), jumpOp[u]);
      } else {
        jump[v] = u;
        jumpOp[v] = c;
        jumpUp[v] = jumpDown[v] = value[v];
      }
      dfs(v, u);
    }
  };
  dfs(0, -1);
  auto query = [&](int x, int y) {
    T left = {-2, -2, -2}, right = {-2, -2, -2};
    char opL = '+', opR = '+';
    while (depth[y] > depth[x]) {
      if (depth[jump[y]] < depth[x]) {
        right = merge(value[y], right, opR);
        opR = lastOp[y];
        y = parent[y];
      } else {
        right = merge(jumpDown[y], right, opR);
        opR = jumpOp[y];
        y = jump[y];
      }
    }
    while (depth[x] > depth[y]) {
      if (depth[jump[x]] < depth[y]) {
        left = merge(left, value[x], opL);
        opL = lastOp[x];
        x = parent[x];
      } else {
        left = merge(left, jumpUp[x], opL);
        opL = jumpOp[x];
        x = jump[x];
      }
    }
    while (x != y) {
      if (jump[x] == jump[y]) {
        left = merge(left, value[x], opL);
        opL = lastOp[x];
        right = merge(value[y], right, opR);
        opR = lastOp[y];
        x = parent[x];
        y = parent[y];
      } else {
        left = merge(left, jumpUp[x], opL);
        opL = jumpOp[x];
        right = merge(jumpDown[y], right, opR);
        opR = jumpOp[y];
        x = jump[x];
        y = jump[y];
      }
    }
    return merge(merge(left, value[x], opL), right, opR);
  };
  while (q--) {
    int x, y;
    cin >> x >> y;
    x--; y--;
    auto [a, b, c] = query(x, y);
    cout << (0ll + max(0, a) + b + max(0, c)) % MOD << '\n';
  }
}