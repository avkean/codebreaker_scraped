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

const int MOD = 1e9+7;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int Q;
  cin >> Q;
  vector<int> ms(Q);
  int maxM = 0;
  for (int i = 0; i < Q; ++i) cin >> ms[i], mxto(maxM, ms[i]);
  mxto(maxM, 1);
  vector<int> spf(maxM+1, 0), primes;
  spf[1] = 1;
  for (int i = 2; i <= maxM; ++i) {
    if (spf[i] == 0) {
      spf[i] = i;
      primes.pb(i);
    }
    for (int p : primes) {
      ll v = 1ll * p * i;
      if (v > maxM) break;
      spf[v] = p;
      if (p == spf[i]) break;
    }
  }
  const ll inv2 = (MOD+1) / 2;
  string out;
  out.reserve(Q * 3);
  for (int m : ms) {
    if (m == 1) {
      out += "1\n";
      continue;
    }
    int x = m;
    ll tau_mod = 1;
    while (x > 1) {
      int p = spf[x];
      int cnt = 0;
      while (x % p == 0) {
        x /= p;
        ++cnt;
      }
      tau_mod = (tau_mod * ((2ll*cnt + 1) % MOD)) % MOD;
    }
    ll ans = ((tau_mod + 1) % MOD) * inv2 % MOD;
    out += to_string(ans);
    out += '\n';
  }
  cout << out;
}