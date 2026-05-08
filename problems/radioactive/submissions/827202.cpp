#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

const ll MOD = 1e9+7;

vector<ll> mul_poly(const vector<ll> &a, const vector<ll> &b, const vector<ll> &rec) {
  int k = rec.size();
  vector<ll> tmp(2*k - 1, 0);
  for (int i = 0; i < k; ++i) if (a[i]) for (int j = 0; j < k; ++j) if (b[j]) tmp[i+j] = (tmp[i+j] + a[i] * b[j]) % MOD;
  for (int i = 2*k - 2; i >= k; --i) if (tmp[i]) {
    ll val = tmp[i];
    tmp[i] = 0;
    for (int j = 1; j <= k; ++j) tmp[i-j] = (tmp[i-j] + val * rec[j-1]) % MOD;
  }
  vector<ll> res(k);
  for (int i = 0; i < k; ++i) res[i] = tmp[i] % MOD;
  return res;
}

ll linearrecurrence(const vector<ll> &init, const vector<ll> &rec, ull n) {
  int k = rec.size();
  if (n < (ull)init.size()) return init[(size_t)n];
  vector<ll> polres(k, 0), polbase(k, 0);
  polres[0] = 1;
  if (k > 1) polbase[1] = 1;
  else polbase[0] = rec[0];
  ull e = n;
  while (e > 0) {
    if (e & 1ull) polres = mul_poly(polres, polbase, rec);
    polbase = mul_poly(polbase, polbase, rec);
    e >>= 1;
  }
  ll ans = 0;
  for (int i = 0; i < k; ++i) ans = (ans + polres[i] * init[i]) % MOD;
  return ans;
}

ll modpow(ll a, ull e) {
  ll r = 1;
  while (e) {
    if (e & 1) r = (r * a) % MOD;
    a = (a * a) % MOD;
    e >>= 1;
  }
  return r;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  ull N;
  ll C;
  cin >> N >> C;
  if ((ull)C >= N) {
    cout << modpow(2, N) % MOD << '\n';
    return 0;
  }
  int k = (int)C + 1;
  vector<ll> rec(k, 1), init(k, 0);
  for (int n = 0; n < k; ++n) {
    ll val = 0;
    for (int i = 1; i <= k; ++i) {
      int idx = n - i;
      if (idx >= 0) val = (val + init[idx]) % MOD;
      else if (idx == -1) val = (val + 1) % MOD;
      else break;
    }
    init[n] = val;
  }
  ll answer = linearrecurrence(init, rec, N);
  cout << answer % MOD;
}