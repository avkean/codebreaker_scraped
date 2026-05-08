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

const ll INF = (ll)9e18;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, L;
  cin >> N >> L;
  vector<int> S(N+1);
  vector<vector<int>> stairs(N+1);
  for (int i = 1; i <= N; ++i) {
    int Ti;
    cin >> S[i] >> Ti;
    stairs[i].resize(Ti);
    for (int j = 0; j < Ti; ++j) cin >> stairs[i][j];
  }
  unordered_map<int, ll> prev_map;
  prev_map.reserve(1024);
  ll ans = -1;
  for (int i = 1; i <= N; ++i) {
    vector<int> pos;
    if (i == 1) pos.pb(1);
    if (i > 1) for (int u : stairs[i-1]) pos.pb(u);
    for (int u : stairs[i]) pos.pb(u);
    if (i == N) pos.pb(L);
    sort(pos.begin(), pos.end());
    pos.erase(unique(pos.begin(), pos.end()), pos.end());
    int m = (int)pos.size();
    vector<ll> dp(m, INF);
    for (int idx = 0; idx < m; ++idx) {
      int u = pos[idx];
      if (i == 1 && u == 1) dp[idx] = 0;
      auto it = prev_map.find(u);
      if (it != prev_map.end()) mnto(dp[idx], it->sc);
    }
    ll coeff = S[i];
    for (int j = 1; j < m; ++j) {
      ll dist = (ll)(pos[j] - pos[j-1]);
      if (dp[j-1] != INF) mnto(dp[j], dp[j-1] + coeff * dist);
    }
    for (int j = m-2; j >= 0; --j) {
      ll dist = (ll)(pos[j+1] - pos[j]);
      if (dp[j+1] != INF) mnto(dp[j], dp[j+1] + coeff * dist);
    }
    if (i == N) {
      auto it = lower_bound(pos.begin(), pos.end(), L);
      if (it == pos.end() || *it != L) {
        cout << -1;
      } else {
        int idx = (int)(it - pos.begin());
        cout << dp[idx];
      }
      return 0;
    }
    prev_map.clear();
    prev_map.reserve(stairs[i].size()*2+10);
    for (int u : stairs[i]) {
      auto it = lower_bound(pos.begin(), pos.end(), u);
      if (it != pos.end() && *it == u) {
        int idx = (int)(it - pos.begin());
        prev_map[u] = dp[idx];
      } else prev_map[u] = INF;
    }
  }
}