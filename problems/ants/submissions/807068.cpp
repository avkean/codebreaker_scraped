#include <bits/stdc++.h>
#include "ants.h"
using namespace std;
typedef long long ll;

struct Fenwick {
  int n;
  vector<ll> f;
  Fenwick(int n = 0) { init(n); }
  void init(int n_) {
    n = n_;
    f.assign(n+1, 0);
  }
  void add(int i, ll v) {
    for (; i <= n; i += i & -i) f[i] += v;
  }
  ll sum(int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += f[i];
    return s;
  }
  ll range(int l, int r) {
    if (l > r) return 0;
    return sum(r) - sum(l-1);
  }
};

struct FenwickRangeAdd {
  Fenwick bit;
  void init(int n) { bit.init(n); }
  void addRange(int l, int r, ll v) {
    bit.add(l, v);
    if (r+1 <= bit.n) bit.add(r+1, -v);
  }
  ll point(int i) { return bit.sum(i); }
};

static const int MAXN = 1e5;
vector<pair<int, int>> g[MAXN];
int N, E;
vector<ll> Dcur;
int parent[MAXN], depth[MAXN], heavy[MAXN], sz[MAXN];
int head[MAXN], pos[MAXN], curPos;
int edgechild[MAXN];
ll baseP[MAXN];

FenwickRangeAdd deltaP;
Fenwick dangerBIT;
vector<bool> isDanger;

void dfs1(int u) {
  sz[u] = 1;
  heavy[u] = -1;
  for (auto [v, e] : g[u]) {
    if (v == parent[u]) continue;
    parent[v] = u;
    depth[v] = depth[u] + 1;
    edgechild[e] = v;
    baseP[v] = baseP[u] + Dcur[e];
    dfs1(v);
    sz[u] += sz[v];
    if (heavy[u] == -1 || sz[v] > sz[heavy[u]]) heavy[u] = v;
  }
}

void dfs2(int u, int h) {
  head[u] = h;
  pos[u] = ++curPos;
  if (heavy[u] != -1) dfs2(heavy[u], h);
  for (auto [v, e] : g[u]) {
    if (v == parent[u] || v == heavy[u]) continue;
    dfs2(v, v);
  }
}

int lca(int a, int b) {
  while (head[a] != head[b]) {
    if (depth[head[a]] > depth[head[b]]) a = parent[head[a]];
    else b = parent[head[b]];
  }
  return depth[a] < depth[b] ? a : b;
}

ll dangerUp(int u, int anc) {
  ll res = 0;
  while (head[u] != head[anc]) {
    res += dangerBIT.range(pos[head[u]], pos[u]);
    u = parent[head[u]];
  }
  if (u != anc) res += dangerBIT.range(pos[anc]+1, pos[u]);
  return res;
}

void tree(int n, int e, int A[], int B[], int D[]) {
  N = n; E = e;
  Dcur.assign(E, 0);
  isDanger.assign(E, 0);
  for (int i = 0; i < N; ++i) g[i].clear();
  for (int i = 0; i < E; ++i) {
    g[A[i]].push_back({B[i], i});
    g[B[i]].push_back({A[i], i});
    Dcur[i] = D[i];
  }
  parent[0] = -1;
  depth[0] = 0;
  baseP[0] = 0;
  dfs1(0);
  curPos = 0;
  dfs2(0, 0);
  deltaP.init(N);
  dangerBIT.init(N);
}

void adjust(int e, int v) {
  int c = edgechild[e];
  ll diff = v - Dcur[e];
  Dcur[e] = v;
  deltaP.addRange(pos[c], pos[c] + sz[c] - 1, diff);
}

void dangerous(int e) {
  if (isDanger[e]) return;
  isDanger[e] = 1;
  dangerBIT.add(pos[edgechild[e]], 1);
}

void safe(int e) {
  if (!isDanger[e]) return;
  isDanger[e] = 0;
  dangerBIT.add(pos[edgechild[e]], -1);
}

int energy(int x, int y) {
  int L = lca(x, y);
  if (dangerUp(x, L) + dangerUp(y, L) > 0) return 0;
  ll Px = baseP[x] + deltaP.point(pos[x]);
  ll Py = baseP[y] + deltaP.point(pos[y]);
  return (int)(Py - Px);
}