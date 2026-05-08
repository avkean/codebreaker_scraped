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

struct Fenwick {
  int n;
  vc<int> f;
  Fenwick(int n = 0): n(n), f(n+2, 0) {}
  void add(int i, int v) {
    for (++i; i <= n; i += i & -i) f[i] += v;
  }
  int sum(int i) {
    int s = 0;
    for (++i; i > 0; i -= i & -i) s += f[i];
    return s;
  }
  int range(int l, int r) {
    if (l > r) return 0;
    return sum(r) - (l ? sum(l-1) : 0);
  }
  int kth(int k) {
    int pos = 0, cur = 0, LOG = 0;
    while ((1<<LOG) <= n) ++LOG;
    for (int i = LOG; i >= 0; --i) {
      int nxt = pos + (1 << i);
      if (nxt <= n && cur + f[nxt] < k) {
        cur += f[nxt];
        pos = nxt;
      }
    }
    return pos;
  }
};

struct Pt { int x, y; };

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int T;
  cin >> T;
  while (T--) {
    int n;
    cin >> n;
    vc<Pt> a(n);
    rep(i, 0, n) cin >> a[i].x >> a[i].y;
    vc<int> ys;
    ys.reserve(n);
    for (auto &p : a) ys.pb(p.y);
    sort(all(ys));
    ys.erase(unique(all(ys)), ys.end());
    int m = sz(ys);
    for (auto &p : a) p.y = lower_bound(all(ys), p.y) - ys.begin();
    sort(all(a), [](const Pt &A, const Pt &B) {
      if (A.x != B.x) return A.x < B.x;
      return A.y < B.y;
    });
    vv<int> groups;
    for (int i = 0; i < n; ) {
      int j = i;
      groups.emplace_back();
      while (j < n && a[j].x == a[i].x) {
        groups.back().pb(j);
        ++j;
      }
      i = j;
    }
    auto check = [&](int k, int &outx, int &outy) -> bool {
      if (k == 0) {
        outx = 0; outy = 0;
        return 1;
      }
      if (4LL*k > n) return 0;
      Fenwick L(m), R(m);
      rep(i, 0, n) R.add(a[i].y, 1);
      int lc = 0, rc = n;
      rep(g, 0, sz(groups)) {
        for (int idx : groups[g]) {
          R.add(a[idx].y, -1);
          L.add(a[idx].y, 1);
          ++lc; --rc;
        }
        if (lc < 2*k || rc < 2*k) continue;
        int lksi = L.kth(k);
        int lkli = L.kth(lc-k+1);
        int rksi = R.kth(k);
        int rkli = R.kth(rc-k+1);
        int lksv = ys[lksi];
        int lklv = ys[lkli];
        int rksv = ys[rksi];
        int rklv = ys[rkli];
        int low_val = max(lksv, rksv);
        int high_val = min(lklv, rklv);
        if (low_val < high_val) {
          outy = low_val+1;
          int rgroup = g+1;
          if (rgroup >= sz(groups)) continue;
          outx = a[groups[rgroup][0]].x;
          return 1;
        }
      }
      return 0;
    };
    int lo = 0, hi = n/4, best = 0;
    int ansx = 0, ansy = 0;
    while (lo <= hi) {
      int mid = (lo + hi) >> 1;
      int px = 0, py = 0;
      if (check(mid, px, py)) {
        best = mid;
        ansx = px; ansy = py;
        lo = mid+1;
      } else hi = mid-1;
    }
    cout << best << '\n' << ansx << ' ' << ansy << '\n';
  }
}