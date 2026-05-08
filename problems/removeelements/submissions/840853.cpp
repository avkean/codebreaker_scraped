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

struct Fenwick {
  int n;
  vector<int> bit;
  Fenwick(int n = 0): n(n), bit(n+1, 0) {}
  void add(int idx, int val) {
    for (; idx <= n; idx += idx & -idx) bit[idx] += val;
  }
  int sum(int idx) const {
    int r = 0;
    for (; idx > 0; idx -= idx & -idx) r += bit[idx];
    return r;
  }
  void range_add(int l, int r, int val) {
    if (l > r) return;
    add(l, val);
    if (r+1 <= n) add(r+1, -val);
  }
  int point(int pos) const {
    return sum(pos);
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q;
  cin >> n >> q;
  vector<int> a(n+1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  vector<vector<pair<int, int>>> byR(n+1);
  vector<int> ans(q);
  for (int i = 0; i < q; ++i) {
    int x, y;
    cin >> x >> y;
    int L = x+1, R = n-y;
    byR[R].pb({L, i});
  }
  Fenwick bit(n);
  for (int r = 1; r <= n; ++r) {
    if (a[r] <= r) {
      int need = r - a[r];
      int lo = 1, hi = r, best = 0;
      while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (bit.point(mid) >= need) {
          best = mid;
          lo = mid + 1;
        } else hi = mid - 1;
      }
      if (best > 0) bit.range_add(1, best, 1);
    }
    for (auto &pr : byR[r]) {
      int L = pr.fr, qi = pr.sc;
      ans[qi] = bit.point(L);
    }
  }
  for (int x : ans) cout << x << '\n';
}