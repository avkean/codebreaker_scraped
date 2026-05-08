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

const ll MOD = 998244353;

struct Fenwick {
  int n;
  vector<ll> bit;
  Fenwick(int n = 0) { init(n); }
  void init(int _n) { n = _n; bit.assign(n+1, 0); }
  void add(int idx, ll val) {
    val %= MOD;
    if (val < 0) val += MOD;
    for (; idx <= n; idx += idx & -idx) {
      bit[idx] += val;
      if (bit[idx] >= MOD) bit[idx] -= MOD;
    }
  }
  ll sumPrefix(int idx) {
    ll res = 0;
    for (; idx > 0; idx -= idx & -idx) {
      res += bit[idx];
      if (res >= MOD) res -= MOD;
    }
    return res;
  }
  ll rangeSum(int l, int r) {
    if (l > r) return 0;
    ll res = sumPrefix(r) - sumPrefix(l-1);
    res %= MOD;
    if (res < 0) res += MOD;
    return res;
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, Q;
  cin >> N >> Q;
  vector<ll> A(N+1);
  for (int i = 1; i <= N; ++i) {
    ll x;
    cin >> x;
    x %= MOD;
    if (x < 0) x += MOD;
    A[i] = x;
  }
  Fenwick bit0(N), bit1(N), bit2(N);
  for (int i = 1; i <= N; ++i) {
    ll v = A[i];
    bit0.add(i, v);
    bit1.add(i, (v * (i % MOD)) % MOD);
    ll i2 = (ll)i * (ll)i % MOD;
    bit2.add(i, (v * i2) % MOD);
  }
  const ll inv2 = (MOD + 1) / 2;
  while (Q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int x;
      ll v;
      cin >> x >> v;
      v %= MOD;
      if (v < 0) v += MOD;
      ll delta = v - A[x];
      delta %= MOD;
      if (delta < 0) delta += MOD;
      if (delta) {
        bit0.add(x, delta);
        bit1.add(x, (delta * (x % MOD)) % MOD);
        ll x2 = (ll)x * (ll)x % MOD;
        bit2.add(x, (delta * x2) % MOD);
      }
      A[x] = v;
    } else if (type == 2) {
      int x;
      cin >> x;
      ll s0 = bit0.sumPrefix(x);
      ll s1 = bit1.sumPrefix(x);
      ll s2 = bit2.sumPrefix(x);
      ll i = x % MOD;
      ll t1 = (((i+1) % MOD) * ((i+2) % MOD)) % MOD;
      t1 = t1 * inv2 % MOD;
      t1 = t1 * s0 % MOD;
      ll t2coef = ((2*i + 3) % MOD) * inv2 % MOD;
      ll t2 = t2coef * s1 % MOD;
      ll t3 = s2 * inv2 % MOD;
      ll ans = (t1 - t2 + t3) % MOD;
      if (ans < 0) ans += MOD;
      cout << ans << '\n';
    }
  }
}