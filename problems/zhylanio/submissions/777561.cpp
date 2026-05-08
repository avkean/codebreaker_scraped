#include <bits/stdc++.h>
using namespace std;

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

struct PST {
  int Nvals, maxNodes, ptr;
  vc<int> lc, rc, cnt, sum, roots;
  PST(int n, int nvals): Nvals(nvals) {
    int est = max(n*20, nvals*20);
    maxNodes = est+5;
    lc.assign(maxNodes, 0);
    rc.assign(maxNodes, 0);
    cnt.assign(maxNodes, 0);
    sum.assign(maxNodes, 0);
    roots.assign(n+1, 0);
    ptr = 1;
  }
  int newNode(int from = 0) {
    int id = ptr++;
    lc[id] = lc[from];
    rc[id] = rc[from];
    cnt[id] = cnt[from];
    sum[id] = sum[from];
    return id;
  }
  int update(int prev, int l, int r, int pos, int val) {
    int cur = newNode(prev);
    if (l == r) {
      cnt[cur] = cnt[prev] + 1;
      sum[cur] = sum[prev] + val;
      return cur;
    }
    int mid = (l+r) >> 1;
    if (pos <= mid) {
      int leftchild = update(lc[prev], l, mid, pos, val);
      lc[cur] = leftchild;
      rc[cur] = rc[prev];
    } else {
      int rightchild = update(rc[prev], mid+1, r, pos, val);
      rc[cur] = rightchild;
      lc[cur] = lc[prev];
    }
    cnt[cur] = cnt[lc[cur]] + cnt[rc[cur]];
    sum[cur] = sum[lc[cur]] + sum[rc[cur]];
    return cur;
  }
  int query_sum(int rr, int rl, int l, int r, int ql, int qr) {
    if (ql > r || qr < l || ql > qr) return 0;
    if (ql <= l && r <= qr) return sum[rr] - sum[rl];
    int mid = (l+r) >> 1;
    return query_sum(lc[rr], lc[rl], l, mid, ql, qr) + query_sum(rc[rr], rc[rl], mid+1, r, ql, qr);
  }
  int query_cnt(int rr, int rl, int l, int r, int ql, int qr) {
    if (ql > r || qr < l || ql > qr) return 0;
    if (ql <= l && r <= qr) return cnt[rr] - cnt[rl];
    int mid = (l+r) >> 1;
    return query_cnt(lc[rr], lc[rl], l, mid, ql, qr) + query_cnt(rc[rr], rc[rl], mid+1, r, ql, qr);
  }
  int kth(int rr, int rl, int l, int r, int k, const vc<int> &vals) {
    if (l == r) return vals[l-1];
    int leftcnt = cnt[lc[rr]] - cnt[lc[rl]];
    int mid = (l+r) >> 1;
    if (k <= leftcnt) return kth(lc[rr], lc[rl], l, mid, k, vals);
    else return kth(rc[rr], rc[rl], mid+1, r, k-leftcnt, vals);
  }
};

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q;
  cin >> n >> q;
  vc<int> a(n+1);
  rep(i, 1, n+1) cin >> a[i];
  vc<int> vals;
  vals.reserve(n);
  rep(i, 1, n+1) vals.pb(a[i]);
  sort(all(vals));
  vals.erase(unique(all(vals)), vals.end());
  int M = sz(vals);
  PST pst(n, M);
  pst.roots[0] = 0;
  rep(i, 1, n+1) {
    int pos = upper_bound(all(vals), a[i]) - vals.begin();
    pst.roots[i] = pst.update(pst.roots[i-1], 1, M, pos, a[i]);
  }
  auto sumle = [&](int l, int r, int x) -> int {
    if (l > r) return 0;
    int idx = upper_bound(all(vals), x) - vals.begin();
    if (idx == 0) return 0;
    return pst.query_sum(pst.roots[r], pst.roots[l-1], 1, M, 1, idx);
  };
  auto rangesum = [&](int l, int r) -> int {
    if (l > r) return 0;
    return pst.query_sum(pst.roots[r], pst.roots[l-1], 1, M, 1, M);
  };
  auto kth = [&](int l, int r, int k) -> int {
    if (l > r) return 0;
    return pst.kth(pst.roots[r], pst.roots[l-1], 1, M, k, vals);
  };
  while (q--) {
    int l, r, k;
    cin >> l >> r >> k;
    int m = (r-l+1);
    int tot = rangesum(l, r);
    int lo = 1, hi = m, best = m+1;
    while (lo <= hi) {
      int mid = (lo + hi) >> 1;
      int v = kth(l, r, mid);
      int prevsum = 0;
      while (1) {
        int cur = v + prevsum;
        int thresh = cur - k;
        if (thresh < vals.front()) break;
        if (thresh > vals.back()) thresh = vals.back();
        int s = sumle(l, r, thresh);
        if (thresh >= v) s -= v;
        if (s == prevsum) break;
        prevsum = s;
      }
      int finalcur = v + prevsum;
      if (finalcur == tot) {
        best = mid;
        hi = mid-1;
      } else lo = mid+1;
    }
    cout << (m-best+1) << '\n';
  }
}