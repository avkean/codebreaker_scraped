#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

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

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll NEG = (ll)-4e15;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int R, C;
  cin >> R >> C;
  vector<string> g(R);
  for (int i = 0; i < R; ++i) cin >> g[i];
  vector<pair<int, int>> nodes;
  vector<int> score;
  pair<int, int> posC = {-1, -1};
  for (int i = 0; i < R; ++i) for (int j = 0; j < C; ++j) if (g[i][j] == 'C') posC = {i, j};
  for (int i = 0; i < R; ++i) for (int j = 0; j < C; ++j) {
    char ch = g[i][j];
    if (ch >= '2' && ch <= '9') {
      nodes.pb({i, j});
      score.pb(ch-'0');
    }
  }
  int N = (int)nodes.size();
  nodes.pb(posC);
  int M = N+1;
  const int INF = 1e9;
  vector<vector<int>> dist(M, vector<int>(M, INF));
  auto valid = [&](int r, int c) -> bool {
    if (r < 0 || r >= R || c < 0 || c >= C) return 0;
    return g[r][c] != '~';
  };
  vector<pair<int, int>> dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
  for (int s = 0; s < M; ++s) {
    vector<int> d(R*C, INF);
    deque<pair<int, int>> q;
    auto [sr, sc] = nodes[s];
    d[sr*C + sc] = 0;
    q.emplace_back(sr, sc);
    while (!q.empty()) {
      auto [r, c] = q.front();
      q.ppf();
      int cur = d[r*C + c];
      for (auto &di : dirs) {
        int nr = r + di.fr, nc = c + di.sc;
        if (!valid(nr, nc)) continue;
        if (d[nr*C + nc] == INF) {
          d[nr*C + nc] = cur+1;
          q.emplace_back(nr, nc);
        }
      }
    }
    for (int t = 0; t < M; ++t) {
      auto [tr, tc] = nodes[t];
      int val = d[tr*C + tc];
      if (val < INF) dist[s][t] = val;
    }
  }
  if (N == 0) {
    cout << 0;
    return 0;
  }
  int FULL = 1 << N;
  vector<vector<ll>> dp(FULL, vector<ll>(N, NEG));
  int idxc = N;
  for (int i = 0; i < N; ++i) if (dist[idxc][i] < INF) {
    ll val = (ll)score[i] - 2ll * dist[idxc][i];
    mxto(dp[1<<i][i], val);
  }
  for (int mask = 1; mask < FULL; ++mask) {
    for (int last = 0; last < N; ++last) {
      if (!(mask & (1 << last))) continue;
      ll cur = dp[mask][last];
      if (cur == NEG) continue;
      for (int j = 0; j < N; ++j) {
        if (mask & (1 << j)) continue;
        if (dist[last][j] >= INF) continue;
        ll add = (ll)score[j] - 2ll * dist[last][j];
        int nmask = mask | (1 << j);
        mxto(dp[nmask][j], cur + add);
      }
    }
  }
  ll ans = 0;
  for (int mask = 1; mask < FULL; ++mask) for (int last = 0; last < N; ++last) {
    if (!(mask & (1 << last))) continue;
    if (dp[mask][last] == NEG) continue;
    if (dist[last][idxc] >= INF) continue;
    ll total = dp[mask][last] - 2ll * dist[last][idxc];
    mxto(ans, total);
  }
  cout << ans;
}