#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MOD = 1e9+7;
int fact[300], invfact[300];

int modpow(int a, int e) {
  int r = 1;
  while (e) {
    if (e & 1) r = (r * a) % MOD;
    a = (a * a) % MOD;
    e >>= 1;
  }
  return r;
}

void init_factorials(int n) {
  fact[0] = 1;
  rep(i, 1, n+1) fact[i] = (fact[i-1] * i) % MOD;
  invfact[n] = modpow(fact[n], MOD-2);
  for (int i = n; i > 0; --i) invfact[i-1] = invfact[i] * i % MOD;
}

int nCr(int n, int r) {
  if (r > n || r < 0) return 0;
  return fact[n] * invfact[r] % MOD * invfact[n-r] % MOD;
}

int calc(int i, int j, int k) {
  int binomial = nCr(i, j);
  int expo = modpow(k, j);
  int fac = fact[i-j+k];
  return (((binomial * expo) % MOD) * fac) % MOD;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, ans = 0;
  cin >> n;
  init_factorials(n);
  rep(i, 1, n+1) rep(j, 1, i+1) rep(k, 1, j+1) ans = (ans + calc(i, j, k)) % MOD;
  cout << ans;
}