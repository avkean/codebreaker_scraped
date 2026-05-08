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

const ll INF = (ll)4e18;

struct Edge { int to, w; };

vector<ll> dijkstra(int src, const vector<vector<Edge>> &g) {
  int n = g.size();
  vector<ll> dist(n, INF);
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
  dist[src] = 0;
  pq.push({0, src});
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d != dist[u]) continue;
    for (auto &e : g[u]) {
      int v = e.to;
      ll nd = d + e.w;
      if (nd < dist[v]) {
        dist[v] = nd;
        pq.push({nd, v});
      }
    }
  }
  return dist;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int C, N, E;
  cin >> C >> N >> E;
  vector<int> D(C);
  vector<ll> M(C);
  for (int i = 0; i < C; ++i) cin >> D[i] >> M[i];
  vector<vector<Edge>> g(N);
  for (int i = 0; i < E; ++i) {
    int A, B, V;
    cin >> A >> B >> V;
    g[A].pb({B, V});
    g[B].pb({A, V});
  }
  ll baseEarn = 0;
  vector<int> dests;
  vector<ll> money;
  for (int i = 0; i < C; ++i) {
    if (D[i] == 0) baseEarn += M[i];
    else {
      dests.pb(D[i]);
      money.pb(M[i]);
    }
  }
  int K = dests.size();
  vector<int> sources;
  sources.pb(0);
  for (int x : dests) sources.pb(x);
  int S = sources.size();
  vector<vector<ll>> distFrom(S, vector<ll>(N, INF));
  for (int i = 0; i < S; ++i) distFrom[i] = dijkstra(sources[i], g);
  vector<vector<ll>> distMat(S, vector<ll>(S, INF));
  for (int i = 0; i < S; ++i) for (int j = 0; j < S; ++j) distMat[i][j] = distFrom[i][sources[j]];
  int MAXM = 1<<K;
  vector<ll> sumM(MAXM, 0);
  for (int mask = 1; mask < MAXM; ++mask) {
    int b = __builtin_ctz(mask);
    int pm = mask ^ (1<<b);
    sumM[mask] = sumM[pm] + money[b];
  }
  vector<vector<ll>> dp(MAXM, vector<ll>(K, INF));
  for (int i = 0; i < K; ++i) {
    ll d0i = distMat[0][i+1];
    if (d0i < INF) dp[1<<i][i] = d0i;
  }
  for (int mask = 1; mask < MAXM; ++mask) for (int last = 0; last < K; ++last) if (mask & (1<<last)) {
    ll cur = dp[mask][last];
    if (cur >= INF) continue;
    for (int nxt = 0; nxt < K; ++nxt) if (!(mask & (1<<nxt))) {
      ll dlast_nxt = distMat[last+1][nxt+1];
      if (dlast_nxt >= INF) continue;
      int nm = mask | (1<<nxt);
      mnto(dp[nm][nxt], cur + dlast_nxt);
    }
  }
  ll best = 0;
  mxto(best, baseEarn);
  for (int mask = 1; mask < MAXM; ++mask) {
    ll minTour = INF;
    for (int last = 0; last < K; ++last) if (mask & (1<<last)) {
      if (dp[mask][last] >= INF) continue;
      ll back = distMat[last+1][0];
      if (back >= INF) continue;
      mnto(minTour, dp[mask][last] + back);
    }
    if (minTour >= INF) continue;
    ll profit = baseEarn + sumM[mask] - minTour;
    mxto(best, profit);
  }
  if (best < 0) best = 0;
  cout << best;
}