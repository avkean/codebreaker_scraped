#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int N, K;
  cin >> N >> K;
  vector<int> P(K+1, 0);
  P[0] = 1;
  for (int i = 1; i <= K; ++i) {
    long long sum = 0;
    for (int j = 1; ; ++j) {
      int g1 = j*(3*j-1)/2;
      if (g1 > i) break;
      if (j&1) sum += P[i-g1];
      else sum -= P[i-g1];
      int g2 = j*(3*j+1)/2;
      if (g2 > i) break;
      if (j&1) sum += P[i-g2];
      else sum -= P[i-g2];
    }
    sum %= MOD;
    if (sum < 0) sum += MOD;
    P[i] = sum;
  }
  vector<int> D(K+1, 0), dp(K+1, 0);
  dp[0] = D[0] = 1;
  for (int m = 1; ; ++m) {
    long long sm = 1ll*m*(m+1)/2+1ll*m*N;
    if (sm > K) break;
    for (int k = m; k <= K; ++k) {
      int val = dp[k]+dp[k-m];
      if (val >= MOD) val -= MOD;
      dp[k] = val;
    }
    if (m&1) {
      for (int k = 0, idx = sm; idx <= K; ++k, ++idx) {
        int val = D[idx]-dp[k];
        if (val < 0) val += MOD;
        D[idx] = val;
      }
    } else {
      for (int k = 0, idx = sm; idx <= K; ++k, ++idx) {
        int val = D[idx]+dp[k];
        if (val >= MOD) val -= MOD;
        D[idx] = val;
      }
    }
  }
  long long ans = 0;
  for (int i = 0; i <= K; ++i) ans = (ans+1ll*P[i]*D[K-i])%MOD;
  cout << ans;
}