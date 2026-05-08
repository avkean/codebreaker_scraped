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
  ll N;
  cin >> N;
  vector<ll> C(10);
  for (int i = 1; i <= 9; ++i) cin >> C[i];
  ll cmin = LLONG_MAX;
  for (int i = 1; i <= 9; ++i) mnto(cmin, C[i]);
  ll len = N / cmin;
  if (len == 0) {
    cout << 0;
    return 0;
  }
  string ans;
  ans.reserve(len);
  ll rem = N;
  for (ll pos = 0; pos < len; ++pos) {
    for (int d = 9; d >= 1; --d) {
      if (C[d] <= rem) {
        ll need_after = (len - pos - 1) * cmin;
        if (rem - C[d] >= need_after) {
          ans.pb(char('0'+d));
          rem -= C[d];
          break;
        }
      }
    }
  }
  cout << ans;
}