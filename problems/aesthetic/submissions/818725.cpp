#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast")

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

ll distv[2][300000];
bool visited[300000], istreeedge[300000];
int edge[300000][4], parent[300000], parent_edge[300000], depth[300000], uf[300000];

vector<pair<pair<int, int>, int>> adj[300000];
priority_queue<pair<pair<ll, int>, pair<int, int>>> pq;

int find_root(int x) {
  return (x == uf[x]) ? x : (uf[x] = find_root(uf[x]));
}

void relax(int i, int t, int par, int pe, ll d) {
  if (visited[i]) return;
  visited[i] = 1;
  distv[t][i] = d;
  if (t == 0) {
    parent[i] = par;
    parent_edge[i] = pe;
    depth[i] = depth[par] + (i != 0);
  }
  for (auto &e : adj[i]) {
    int to = e.fr.fr;
    int w = e.fr.sc;
    int ei = e.sc;
    if (!visited[to]) pq.push({{-d-w, to}, {i, ei}});
  }
}

int main() {
  int N, M;
  scanf("%d %d", &N, &M);
  for (int i = 0; i < M; ++i) {
    scanf("%d %d %d", &edge[i][0], &edge[i][1], &edge[i][2]);
    edge[i][0]--; edge[i][1]--;
    adj[edge[i][0]].pb({{edge[i][1], edge[i][2]}, i});
    adj[edge[i][1]].pb({{edge[i][0], edge[i][2]}, i});
  }
  for (int i = M-2; i >= 0; --i) edge[i][3] = max(edge[i+1][2], edge[i+1][3]);
  relax(0, 0, 0, -1, 0);
  while (!pq.empty()) {
    auto cur = pq.top();
    pq.pop();
    relax(cur.fr.sc, 0, cur.sc.fr, cur.sc.sc, -cur.fr.fr);
  }
  setval(visited, 0);
  relax(N-1, 1, N-1, -1, 0);
  while (!pq.empty()) {
    auto cur = pq.top();
    pq.pop();
    relax(cur.fr.sc, 1, cur.sc.fr, cur.sc.sc, -cur.fr.fr);
  }
  ll lo = distv[0][N-1];
  ll hi = lo + 1000000000ll;
  while (lo < hi) {
    bool ok = 0;
    ll mid = (lo + hi + 1) / 2;
    for (int i = 0; i < N; ++i) {
      uf[i] = parent[i];
      if (i) istreeedge[parent_edge[i]] = 1;
    }
    for (int i = N-1; i; i = parent[i]) uf[i] = i;
    for (int i = 0; i < M; ++i) if (!istreeedge[i]) {
      int u = edge[i][0];
      int v = edge[i][1];
      int w = edge[i][2];
      if (distv[0][u] + w + distv[1][v] < mid || distv[0][v] + w + distv[1][u] < mid) {
        int a = find_root(u);
        int b = find_root(v);
        if (depth[a] > depth[b]) swap(a, b);
        while (a != b) {
          uf[b] = parent[b];
          b = find_root(b);
        }
      } 
    }
    for (int i = find_root(N-1); i && !ok; i = find_root(parent[i])) {
      int ei = parent_edge[i];
      if (ei < 0) continue;
      ll s1 = distv[0][edge[ei][0]] + edge[ei][2] + edge[ei][3] + distv[1][edge[ei][1]];
      ll s2 = distv[0][edge[ei][1]] + edge[ei][2] + edge[ei][3] + distv[1][edge[ei][0]];
      ok = (mid <= s1 && mid <= s2);
    }
    if (ok) lo = mid;
    else hi = mid-1;
  }
  printf("%lld", lo);
}