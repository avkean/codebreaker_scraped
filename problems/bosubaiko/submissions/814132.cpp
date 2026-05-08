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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int T;
  cin >> T;
  const int INF = 1e9;
  while (T--) {
    string S;
    cin >> S;
    int n = (int)S.size();
    if (n < 3) {
      cout << 0 << '\n';
      continue;
    }
    auto idx = [&](char ch) { return ch == 'D' ? 0 : 1; };
    int dp[2][2];
    for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) dp[a][b] = INF;
    for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) {
      int cost = (a != idx(S[0])) + (b != idx(S[1]));
      mnto(dp[a][b], cost);
    }
    for (int pos = 2; pos < n; ++pos) {
      int ndp[2][2];
      for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) ndp[a][b] = INF;
      int sidx = idx(S[pos]);
      for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) {
        if (dp[a][b] >= INF) continue;
        for (int c = 0; c < 2; ++c) {
          if (b == c && a != b) continue;
          int cost = dp[a][b] + (c != sidx);
          mnto(ndp[b][c], cost);
        }
      }
      for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) dp[a][b] = ndp[a][b];
    }
    int ans = INF;
    for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) mnto(ans, dp[a][b]);
    cout << ans << '\n';
  }
}