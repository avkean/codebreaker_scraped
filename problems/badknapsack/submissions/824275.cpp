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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, C;
  cin >> N >> C;
  vector<int> w(N);
  for (int i = 0; i < N; ++i) cin >> w[i];
  vector<int> freq(C+1, 0);
  for (int x : w) if (x <= C) ++freq[x];
  vector<int> prefixsum(C+1, 0);
  for (int r = 1; r <= C; ++r) prefixsum[r] = prefixsum[r-1] + freq[r] * r;
  vector<char> dp(C+1, 0);
  dp[0] = 1;
  int ans = C;
  for (int r = C; r >= 0; --r) {
    ll sum_small = prefixsum[r];
    if (sum_small <= C-r) {
      int need = C - r - sum_small;
      if (need >= 0 && dp[need]) mnto(ans, C - r);
    }
    if (r > 0) {
      int times = freq[r];
      for (int t = 0; t < times; ++t) for (int s = C; s >= r; --s) if (!dp[s] && dp[s-r]) dp[s] = 1;
    }
  }
  cout << ans;
}