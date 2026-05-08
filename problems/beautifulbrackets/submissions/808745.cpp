#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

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

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MOD = 998244353;

int addmod(int a, int b) { a += b; if (a >= MOD) a -= MOD; return a; }
int submod(int a, int b) { a -= b; if (a < 0) a += MOD; return a; }
int mulmod(ll a, ll b) { return int((a*b) % MOD); }

int modpow(int a, int e) {
  ll r = 1, x = a;
  while (e) {
    if (e & 1) r = (r * x) % MOD;
    x = (x * x) % MOD;
    e >>= 1;
  }
  return (int)r;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  string s;
  cin >> s;
  int n = s.size();
  int N = n+5;
  vector<int> fact(N), invfact(N);
  fact[0] = 1;
  for (int i = 1; i < N; ++i) fact[i] = mulmod(fact[i-1], i);
  invfact[N-1] = modpow(fact[N-1], MOD-2);
  for (int i = N-2; i >= 0; --i) invfact[i] = mulmod(invfact[i+1], i+1);
  auto C = [&](int nn, int kk) -> int {
    if (kk < 0 || kk > nn) return 0;
    return mulmod(fact[nn], mulmod(invfact[kk], invfact[nn-kk]));
  };
  vector<int> pow2(n+1);
  pow2[0] = 1;
  for (int i = 1; i <= n; ++i) pow2[i] = addmod(pow2[i-1], pow2[i-1]);
  vector<vector<int>> prefc(n+1, vector<int>(n+1, 0));
  for (int q = 0; q <= n; ++q) {
    int acc = 0;
    for (int r = 0; r <= q; ++r) {
      acc = addmod(acc, C(q, r));
      prefc[q][r] = acc;
    }
    for (int r = q+1; r <= n; ++r) prefc[q][r] = acc;
  }
  vector<int> pref_open(n+1, 0), pref_q(n+1, 0);
  for (int i = 0; i < n; ++i) {
    pref_open[i+1] = pref_open[i] + (s[i] == '(');
    pref_q[i+1] = pref_q[i] + (s[i] == '?');
  }
  vector<int> suf_close(n+1, 0), suf_q(n+1, 0);
  for (int i = n-1; i >= 0; --i) {
    suf_close[i] = suf_close[i+1] + (s[i] == ')');
    suf_q[i] = suf_q[i+1] + (s[i] == '?');
  }
  ll answer = 0;
  for (int k = 1; k <= n; ++k) {
    ll ways_k = 0;
    for (int p = 0; p < n; ++p) {
      if (s[p] == ')') continue;
      int fop = pref_open[p];
      int qp = pref_q[p];
      int nt = k-1-fop;
      if (nt < 0 || nt > qp) continue;
      int wp = C(qp, nt);
      int fcs = suf_close[p+1];
      int qs = suf_q[p+1];
      int ncfq = max(0, k - fcs);
      if (ncfq > qs) continue;
      int ws = 0;
      if (ncfq == 0) ws = pow2[qs];
      else {
        int ps = prefc[qs][ncfq-1];
        ws = submod(pow2[qs], ps);
      }
      int contrib = mulmod(wp, ws);
      ways_k += contrib;
      if (ways_k >= (1ll << 62)) ways_k %= MOD;
    }
    ways_k %= MOD;
    answer += ways_k;
    if (answer >= (1ll << 62)) answer %= MOD;
  }
  cout << answer % MOD;
}