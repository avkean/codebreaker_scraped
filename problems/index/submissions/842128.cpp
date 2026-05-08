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
  vector<int> f;
  Fenwick(int n = 0): n(n), f(n+1, 0) {}
  void add(int i, int delta) {
    for (; i <= n; i += i & -i) f[i] += delta;
  }
  int sum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += f[i];
    return s;
  }
  int rangesum(int l, int r) {
    if (l > r) return 0;
    return sum(r) - sum(l-1);
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q;
  cin >> n >> q;
  vector<int> p(n+1);
  int maxp = 0;
  for (int i = 1; i <= n; ++i) cin >> p[i], mxto(maxp, p[i]);
  struct Query { int l, r, lo, hi; };
  vector<Query> qs(q);
  for (int i = 0; i < q; ++i) {
    int l, r;
    cin >> l >> r;
    qs[i].l = l;
    qs[i].r = r;
    int len = r-l+1;
    qs[i].lo = 0;
    qs[i].hi = len;
  }
  int maxval = max(maxp, n);
  vector<vector<int>> posbyvalue(maxval+1);
  for (int i = 1; i <= n; ++i) if (p[i] <= maxval) posbyvalue[p[i]].pb(i);
  Fenwick bit(n);
  vector<vector<int>> groups(maxval+2);
  vector<int> usedmids, addedindices;
  usedmids.reserve(1024);
  addedindices.reserve(n);
  bool changed = 1;
  while (1) {
    usedmids.clear();
    bool any = 0;
    for (int i = 0; i < q; ++i) {
      if (qs[i].lo < qs[i].hi) {
        any = 1;
        int mid = (qs[i].lo + qs[i].hi + 1) >> 1;
        groups[mid].pb(i);
        usedmids.pb(mid);
      }
    }
    if (!any) break;
    sort(usedmids.begin(), usedmids.end());
    usedmids.erase(unique(usedmids.begin(), usedmids.end()), usedmids.end());
    sort(usedmids.rbegin(), usedmids.rend());
    addedindices.clear();
    int curval = maxval;
    for (int mid : usedmids) {
      while (curval >= mid) {
        if (curval <= maxval) for (int idx : posbyvalue[curval]) {
          bit.add(idx, 1);
          addedindices.pb(idx);
        }
        --curval;
      }
      for (int qi : groups[mid]) {
        int cnt = bit.rangesum(qs[qi].l, qs[qi].r);
        if (cnt >= mid) qs[qi].lo = mid;
        else qs[qi].hi = mid-1;
      }
      groups[mid].clear();
    }
    for (int idx : addedindices) bit.add(idx, -1);
  }
  for (int i = 0; i < q; ++i) cout << qs[i].lo << '\n';
}