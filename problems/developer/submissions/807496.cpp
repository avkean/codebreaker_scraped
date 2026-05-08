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

const ll INF = (1ll << 60);

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vector<ll> a(n+1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  auto buildc = [&](int i) {
    int L = max(1, i-4);
    int R = min(n, i+4);
    vector<ll> v;
    v.reserve((R-L+1)*3);
    for (int j = L; j <= R; ++j) {
      v.pb(a[j]-1);
      v.pb(a[j]);
      v.pb(a[j]+1);
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    return v;
  };
  vector<ll> prevc = buildc(1);
  int mprev = (int)prevc.size();
  vector<array<ll, 2>> dp_prev(mprev);
  for (int i = 0; i < mprev; ++i) dp_prev[i][0] = dp_prev[i][1] = llabs(a[1] - prevc[i]);
  unordered_map<ll, int> previdx;
  previdx.reserve(mprev*2+3);
  for (int i = 0; i < mprev; ++i) previdx[prevc[i]] = i;
  for (int pos = 2; pos <= n; ++pos) {
    vector<ll> curc = buildc(pos);
    int mcur = (int)curc.size();
    vector<array<ll, 2>> dp_cur(mcur);
    for (int i = 0; i < mcur; ++i) dp_cur[i][0] = dp_cur[i][1] = INF;
    for (int j = 0; j < mcur; ++j) {
      ll y = curc[j];
      ll cost = llabs(a[pos] - y);
      auto it = previdx.find(y);
      if (it != previdx.end()) {
        int idx = it->sc;
        mnto(dp_cur[j][0], dp_prev[idx][0] + cost);
        mnto(dp_cur[j][1], dp_prev[idx][1] + cost);
      }
    }
    for (int i0 = 0; i0 < mprev; ++i0) {
      ll y0 = prevc[i0];
      ll dpfpv = dp_prev[i0][1], dvfpp = dp_prev[i0][0];
      if (dpfpv >= INF && dvfpp >= INF) continue;
      for (int j = 0; j < mcur; ++j) {
        ll y = curc[j];
        ll cost = llabs(a[pos] - y);
        if (y0 < y) mnto(dp_cur[j][0], dpfpv + cost);
        if (y0 > y) mnto(dp_cur[j][1], dvfpp + cost);
      }
    }
    prevc.swap(curc);
    mprev = (int)prevc.size();
    dp_prev.swap(dp_cur);
    previdx.clear();
    previdx.reserve(mprev*2+3);
    for (int i = 0; i < mprev; ++i) previdx[prevc[i]] = i;
  }
  ll ans = INF;
  for (int i = 0; i < mprev; ++i) {
    mnto(ans, dp_prev[i][0]);
    mnto(ans, dp_prev[i][1]);
  }
  cout << ans;
}