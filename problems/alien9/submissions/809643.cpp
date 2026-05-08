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

static ll dp[65][65][2][2];

ll solve(ll n) {
  if (n == 0) return 0;
  vector<int> bits;
  while (n) {
    bits.pb(n&1);
    n >>= 1;
  }
  reverse(bits.begin(), bits.end());
  int B = bits.size();
  ll ans = 0;
  for (int L = 1; L <= B; L += 2) {
    int k = L-1;
    int need = k / 2;
    setval(dp, 0);
    dp[1][0][1][(L == B && bits[0] == 1)] = 1;
    for (int pos = 1; pos < L; ++pos) for (int ch = 0; ch <= need; ++ch) for (int last = 0; last <= 1; ++last) for (int tight = 0; tight <= 1; ++tight) {
      ll cur = dp[pos][ch][last][tight];
      if (!cur) continue;
      int lim = tight ? bits[pos] : 1;
      for (int b = 0; b <= lim; ++b) {
        int nch = ch + (b != last);
        if (nch > need) continue;
        int ntight = tight && (b == lim);
        dp[pos+1][nch][b][ntight] += cur;
      }
    }
    for (int last = 0; last <= 1; ++last) for (int tight = 0; tight <= 1; ++tight) ans += dp[L][need][last][tight];
  }
  return ans;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  ll n;
  cin >> n;
  cout << solve(n);
}