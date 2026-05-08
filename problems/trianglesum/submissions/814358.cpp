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
  int n, k;
  cin >> n >> k;
  vector<vector<ll>> diag(2*n);
  for (int i = 0; i < n; ++i) {
    vector<int> row(n);
    for (int j = 0; j < n; ++j) cin >> row[j];
    vector<ll> suff(n+1);
    suff[n] = 0;
    for (int j = n-1; j >= 0; --j) suff[j] = suff[j+1] + row[j];
    for (int j = 0; j <= n; ++j) {
      int d = i+j;
      diag[d].pb(suff[j]);
    }
  }
  vector<int> start_i(2*n);
  for (int d = 0; d < 2*n; ++d) {
    start_i[d] = max(0, d-n);
    auto &v = diag[d];
    for (int idx = 1; idx < v.size(); ++idx) v[idx] += v[idx-1];
  }
  auto get_suff = [&](int i, int j) -> ll {
    int d = i+j;
    int s = start_i[d];
    int idx = i - s;
    ll val = diag[d][idx] - (idx ? diag[d][idx-1] : 0ll);
    return val;
  };
  auto get_diag_range = [&](int d, int i_start, int len) -> ll {
    int s = start_i[d];
    int idx0 = i_start - s;
    int idx1 = idx0 + len - 1;
    if (idx0 < 0 || idx1 >= diag[d].size()) return 0ll;
    ll res = diag[d][idx1] - (idx0 ? diag[d][idx0-1] : 0ll);
    return res;
  };
  vector<ll> Scol(n+1, 0);
  for (int c = 0; c <= n; ++c) {
    ll sum = 0;
    for (int t = 0; t < k; ++t) sum += get_suff(t, c);
    Scol[c] = sum;
  }
  ll best = 0;
  bool first = 1;
  for (int r = 0; r <= n-k; ++r) {
    if (r > 0) for (int c = 0; c <= n; ++c) Scol[c] += get_suff(r+k-1, c) - get_suff(r-1, c);
    for (int c = 0; c <= n-k; ++c) {
      int D = r + c + k;
      ll diagsum = get_diag_range(D, r, k);
      ll S = Scol[c] - diagsum;
      if (first || S > best) {
        best = S;
        first = 0;
      }
    }
  }
  cout << best;
}