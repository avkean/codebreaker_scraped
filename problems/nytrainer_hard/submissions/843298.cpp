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

const int NEG = -1e9;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vector<ll> r(m);
  for (int i = 0; i < m; ++i) cin >> r[i];
  vector<int> s(m), y(m);
  for (int i = 0; i < m; ++i) cin >> s[i];
  for (int i = 0; i < m; ++i) cin >> y[i];
  ll lo = 0, hi = 0;
  for (int i = 0; i < m; ++i) mxto(hi, r[i]);
  auto feasible = [&](ll T) -> bool {
    struct R { int L, U; };
    vector<R> a;
    a.reserve(m);
    for (int i = 0; i < m; ++i) {
      if (r[i] < T) continue;
      ll di = min<ll>(y[i], r[i] - T);
      ll Li = (ll)s[i] - di;
      mxto(Li, 0);
      ll Ui = (ll)s[i] + di;
      if (Li > n) continue;
      if (Ui < 0) continue;
      a.pb({(int)Li, (int)min<ll>(Ui, n)});
    }
    if (a.empty()) return 0;
    static vector<int> dp;
    dp.assign(n+1, NEG);
    dp[0] = 0;
    for (auto &it : a) {
      int Li = it.L, Ui = it.U, extra = Ui - Li;
      for (int b = n - Li; b >= 0; --b) {
        if (dp[b] == NEG) continue;
        int nb = b + Li, val = dp[b] + extra;
        mnto(val, n);
        mxto(dp[nb], val);
      }
    }
    for (int b = 0; b <= n; ++b) if (dp[b] >= 0 && b <= n && b + dp[b] >= n) return 1;
    return 0;
  };
  ll ans = -1;
  while (lo <= hi) {
    ll mid = (lo + hi) >> 1;
    if (feasible(mid)) {
      lo = mid + 1;
      ans = mid;
    } else hi = mid - 1;
  }
  if (ans == -1) {
    cout << "just cry lah!";
  } else cout << ans;
}