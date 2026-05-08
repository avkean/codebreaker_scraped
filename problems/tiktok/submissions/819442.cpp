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

const ll INF = (ll)4e18;

inline int pos_r(int pos, int n) {
  if (pos == n) return 0;
  return pos % n;
}

inline ll cyc_dist(ll L, ll u, ll v) {
  ll d1 = (v - u) % L; if (d1 < 0) d1 += L;
  ll d2 = L - d1;
  return d1 < d2 ? d1 : d2;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int tc;
  cin >> tc;
  ll total_answer = 0;
  for (int case_id = 1; case_id <= tc; ++case_id) {
    int n, m;
    cin >> n >> m;
    vector<int> a(m);
    for (int i = 0; i < m; ++i) cin >> a[i];
    if (m == 0) continue;
    ll L = 1ll * n * n;
    int prev_r = -1;
    vector<ll> prev_min_dp;
    prev_min_dp.resize(n);
    bool prev_has_extra = 0;
    ll prev_extra_u = 0, prev_extra_dp = INF;
    {
      int r = pos_r(a[0], n);
      for (int t = 0; t < n; ++t) {
        ll u = r + 1ll * t * n;
        prev_min_dp[t] = cyc_dist(L, 0, u);
      }
      ll hour_u = (1ll * r * n) % L;
      bool coincide = 0;
      for (int t = 0; t < n; ++t) if (prev_min_dp[t] == cyc_dist(L, 0, r + 1ll*t*n) && (r + 1ll * t * n) % L == hour_u) { coincide = 1; break; }
      if (!coincide) {
        prev_has_extra = 1;
        prev_extra_u = hour_u;
        prev_extra_dp = cyc_dist(L, 0, hour_u);
      } else prev_has_extra = 0;
      prev_r = r;
    }
    for (int i = 1; i < m; ++i) {
      int rc = pos_r(a[i], n);
      vector<ll> prefA(n), sufB(n), prefE(n), sufD(n);
      for (int t = 0; t < n; ++t) {
        ll u = prev_r + 1ll * t * n;
        ll valA = prev_min_dp[t] - u;
        ll valE = prev_min_dp[t] + u + L;
        if (t == 0) {
          prefA[t] = valA;
          prefE[t] = valE;
        } else {
          prefA[t] = min(prefA[t-1], valA);
          prefE[t] = min(prefE[t-1], valE);
        }
      }
      for (int t = n-1; t >= 0; --t) {
        ll u = prev_r + 1ll * t * n;
        ll valB = prev_min_dp[t] - u + L;
        ll valD = prev_min_dp[t] + u;
        if (t == n-1) {
          sufB[t] = valB;
          sufD[t] = valD;
        } else {
          sufB[t] = min(sufB[t+1], valB);
          sufD[t] = min(sufD[t+1], valD);
        }
      }
      vector<ll> cur_min_dp(n, INF);
      for (int s = 0; s < n; ++s) {
        ll v = rc + 1ll * s * n;
        ll t0 = v - prev_r;
        int k;
        if (t0 >= 0) k = (int)(t0 / n);
        else k = -1;
        ll candF = INF;
        if (k >= 0) mnto(candF, v + prefA[k]);
        if (k+1 <= n-1) mnto(candF, v + sufB[k+1]);
        int idx;
        if (t0 >= 0) idx = (int)((t0 + n - 1) / n);
        else idx = 0;
        ll candB = INF;
        if (idx <= n-1) mnto(candB, sufD[idx] - v);
        if (idx >= 1) mnto(candB, prefE[idx-1] - v);
        cur_min_dp[s] = min(candB, candF);
      }
      if (prev_has_extra) {
        for (int s = 0; s < n; ++s) {
          ll v = rc + 1ll * s * n;
          ll cand = prev_extra_dp + cyc_dist(L, prev_extra_u, v);
          mnto(cur_min_dp[s], cand);
        }
      }
      ll cur_hour_u = (1ll * rc * n) % L;
      bool cur_has_extra = 1;
      ll cur_extra_dp = INF;
      {
        ll v = cur_hour_u;
        ll t0 = v - prev_r;
        int k = (t0 >= 0 ? (int)(t0 / n) : -1);
        ll candF = INF;
        if (k >= 0) mnto(candF, v + prefA[k]);
        if (k+1 <= n-1) mnto(candF, v + sufB[k+1]);
        int idx = (t0 >= 0 ? (int)((t0 + n - 1) / n) : 0);
        ll candB = INF;
        if (idx <= n-1) mnto(candB, sufD[idx] - v);
        if (idx >= 1) mnto(candB, prefE[idx-1] - v);
        cur_extra_dp = min(candF, candB);
      }
      if (prev_has_extra) {
        ll cand = prev_extra_dp + cyc_dist(L, prev_extra_u, cur_hour_u);
        mnto(cur_extra_dp, cand);
      }
      bool coincide = 0;
      if ((cur_hour_u - rc) % n == 0) {
        ll sidx = (cur_hour_u - rc) / n;
        if (sidx >= 0 && sidx < n) {
          mnto(cur_min_dp[sidx], cur_extra_dp);
          cur_has_extra = 0;
        }
      }
      prev_r = rc;
      prev_min_dp.swap(cur_min_dp);
      prev_has_extra = cur_has_extra;
      prev_extra_u = cur_hour_u;
      prev_extra_dp = cur_extra_dp;
    }
    ll ans = INF;
    for (int t = 0; t < n; ++t) mnto(ans, prev_min_dp[t]);
    if (prev_has_extra) mnto(ans, prev_extra_dp);
    total_answer += ans * case_id;
  }
  cout << total_answer;
}