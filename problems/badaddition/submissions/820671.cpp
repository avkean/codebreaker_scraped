#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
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

const ll MOD = 1e9+7;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  ll n;
  ull k;
  cin >> n >> k;
  vector<int> nd;
  {
    ll t = n;
    if (t == 0) nd.pb(0);
    while (t > 0) {
      nd.pb(t%10); t/= 10;
    }
  }
  int m = nd.size();
  int N = 1;
  for (int i = 0; i < m; ++i) N *= 10;
  vector<ll> pow10_64(2*m+1, 1);
  for (int i = 1; i <= 2*m; ++i) pow10_64[i] = pow10_64[i-1] * 10ll;
  vector<ll> pow10mod(m+1, 1);
  for (int i = 1; i <= m; ++i) pow10mod[i] = (pow10mod[i-1] * 10ll) % MOD;
  ll pow10m = pow10_64[m];
  vector<int> next0(N);
  vector<ll> c0(N), d0(N);
  for (int L = 0; L < N; ++L) {
    int tmp = L;
    vector<int> a(m, 0);
    for (int i = 0; i < m; ++i) {
      a[i] = tmp % 10;
      tmp /= 10;
    }
    ll T = 0;
    int lentotal = 0;
    for (int i = m-1; i >= 0; --i) {
      int ni = (i < nd.size()) ? nd[i] : 0;
      int si = a[i] + ni;
      int leni = (si >= 10 ? 2 : 1);
      T = T * pow10_64[leni] + si;
      lentotal += leni;
    }
    next0[L] = int(T % pow10m);
    d0[L] = (T / pow10m) % MOD;
    int exp = lentotal - m;
    ll cc = 1;
    for (int e = 0; e < exp; ++e) cc = (cc * 10ll) % MOD;
    c0[L] = cc;
  }
  if (k == 0) {
    cout << 0;
    return 0;
  }
  int LOG = 0;
  while ((1ull << LOG) <= k) ++LOG;
  vector<vector<int>> nxt(LOG, vector<int>(N));
  vector<vector<ll>> C(LOG, vector<ll>(N));
  vector<vector<ll>> D(LOG, vector<ll>(N));
  for (int i = 0; i < N; ++i) {
    nxt[0][i] = next0[i];
    C[0][i] = c0[i];
    D[0][i] = d0[i];
  }
  for (int p = 1; p < LOG; ++p) for (int i = 0; i < N; ++i) {
    int mid = nxt[p-1][i];
    nxt[p][i] = nxt[p-1][mid];
    ll c1 = C[p-1][i], d1 = D[p-1][i];
    ll c2 = C[p-1][mid], d2 = D[p-1][mid];
    C[p][i] = (c2 * c1) % MOD;
    D[p][i] = ((c2 * d1) % MOD + d2) % MOD;
  }
  int cur = 0;
  ll accC = 1, accD = 0;
  ull rem = k;
  for (int p = 0; rem; ++p) {
    if (rem & 1ull) {
      ll nc = (C[p][cur] * accC) % MOD;
      ll ndv = ((C[p][cur] * accD) % MOD + D[p][cur]) % MOD;
      accC = nc; accD = ndv;
      cur = nxt[p][cur];
    }
    rem >>= 1ull;
  }
  ll A_k = accD % MOD;
  ll L_k = cur % MOD;
  ll ans = ((A_k * pow10mod[m]) % MOD + L_k) % MOD;
  cout << ans;
}