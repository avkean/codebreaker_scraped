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

const ll INF = (ll)9e18;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  ll T;
  cin >> N >> T;
  vector<int> K(N);
  vector<vector<int>> V(N);
  for (int i = 0; i < N; ++i) {
    cin >> K[i];
    V[i].resize(K[i]);
    for (int j = 0; j < K[i]; ++j) cin >> V[i][j];
  }
  struct Sol { int mask; ll cost; };
  vector<vector<Sol>> problems(N);
  for (int i = 0; i < N; ++i) {
    int M;
    cin >> M;
    problems[i].reserve(M);
    for (int j = 0; j < M; ++j) {
      int L; ll c;
      cin >> L >> c;
      int mask = 0;
      for (int t = 0; t < L; ++t) {
        int idx;
        cin >> idx;
        if (0 <= idx && idx < K[i]) mask |= (1 << idx);
      }
      problems[i].pb({mask, c});
    }
  }
  vector<array<ll, 101>> bestcostperproblem(N);
  for (int i = 0; i < N; ++i) {
    int Ki = K[i], S = 1 << Ki;
    vector<ll> dp(S, INF);
    dp[0] = 0;
    for (auto &sol : problems[i]) {
      int s = sol.mask;
      ll c = sol.cost;
      vector<ll> ndp = dp;
      for (int mask = 0; mask < S; ++mask) {
        if (dp[mask] == INF) continue;
        int nmask = mask | s;
        if (ndp[nmask] > dp[mask] + c) ndp[nmask] = dp[mask] + c;
      }
      dp.swap(ndp);
    }
    array<ll, 101> best;
    best.fill(INF);
    for (int mask = 0; mask < S; ++mask) {
      if (dp[mask] == INF) continue;
      int marks = 0;
      for (int b = 0; b < Ki; ++b) if (mask & (1 << b)) marks += V[i][b];
      if (marks <= 100 && best[marks] > dp[mask]) best[marks] = dp[mask];
    }
    mnto(best[0], dp[0]);
    bestcostperproblem[i] = best;
  }
  int maxtotalmarks = N * 100;
  vector<ll> dp_total(maxtotalmarks+1, INF);
  dp_total[0] = 0;
  for (int i = 0; i < N; ++i) {
    int curmaxmarks = i * 100;
    vector<ll> ndp(maxtotalmarks+1, INF);
    for (int m = 0; m <= curmaxmarks; ++m) {
      if (dp_total[m] == INF) continue;
      for (int v = 0; v <= 100; ++v) {
        ll cost = bestcostperproblem[i][v];
        if (cost == INF) continue;
        int nm = m + v;
        if (ndp[nm] > dp_total[m] + cost) ndp[nm] = dp_total[m] + cost;
      }
    }
    dp_total.swap(ndp);
  }
  int ans = 0;
  for (int m = 0; m <= maxtotalmarks; ++m) if (dp_total[m] <= T) ans = m;
  cout << ans;
}