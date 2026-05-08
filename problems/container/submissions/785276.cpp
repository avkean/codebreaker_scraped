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
  int n, k;
  cin >> n >> k;
  int B = max(1, (int)sqrt(n));
  vector<int> cnt(n+1, 0);
  vector<vector<array<int, 2>>> ops(B+1);
  vector<tuple<int, int, int>> large_ops;
  while (k--) {
    int a, l, d;
    cin >> a >> l >> d;
    if (d <= B) ops[d].pb({a, l});
    else large_ops.pb({a, l, d});
  }
  for (auto [a, l, d] : large_ops) {
    for (int t = 0, pos = a; t < l && pos <= n; ++t, pos += d) cnt[pos]++;
  }
  for (int d = 1; d <= B; ++d) {
    if (ops[d].empty()) continue;
    vector<vector<int>> diff(d);
    for (int r = 0; r < d; ++r) diff[r].assign(n/d+3, 0);
    for (auto [a, l] : ops[d]) {
      int r = a % d;
      int m = (a-r) / d;
      diff[r][m]++;
      diff[r][m+l]--;
    }
    for (int r = 0; r < d; ++r) {
      int cur = 0;
      for (int m = 0;; ++m) {
        int pos = r + m * d;
        if (pos > n) break;
        cur += diff[r][m];
        if (pos >= 1) cnt[pos] += cur;
      }
    }
  }
  for (int i = 1; i <= n; ++i) cout << cnt[i] << ' ';
}