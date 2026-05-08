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

static const ll INF = LLONG_MAX / 4;

ll solve() {
  int E, W;
  cin >> E >> W;
  vector<vector<ll>> X(E, vector<ll>(W));
  for (int i = 0; i < E; ++i) for (int j = 0; j < W; ++j) cin >> X[i][j];
  vector<vector<ll>> dp(E, vector<ll>(E, 0));
  for (int i = 0; i < E; ++i) {
    vector<ll> curr(W, INF);
    for (int j = i; j < E; ++j) {
      for (int k = 0; k < W; ++k) mnto(curr[k], X[j][k]);
      ll sum = 0;
      for (int k = 0; k < W; ++k) sum += curr[k];
      dp[i][j] = sum;
    }
  }
  vector<vector<ll>> dp2(E, vector<ll>(E, INF));
  for (int j = 0; j < E; ++j) {
    dp2[j][j] = 2 * dp[j][j];
    for (int i = j-1; i >= 0; --i) for (int k = i; k < j; ++k) mnto(dp2[i][j], dp2[i][k] + dp2[k+1][j] - 2 * dp[i][j]);
  }
  return dp2[0][E-1];
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int T;
  cin >> T;
  for (int tc = 1; tc <= T; ++tc) {
    cout << "Case #" << tc << ": " << solve() << '\n';
  }
}