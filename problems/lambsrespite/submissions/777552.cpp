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

const int INF = 9e18;

struct Node {
  int sum, mpref, msuf, msub;
  Node(int s = 0, int a = INF, int b = INF, int c = INF): sum(s), mpref(a), msuf(b), msub(c) {}
};

int N;
vc<int> arr;
vc<Node> seg;

Node mergeNode(const Node &L, const Node &R) {
  if (L.mpref == INF) return R;
  if (R.mpref == INF) return L;
  Node res;
  res.sum = L.sum + R.sum;
  res.mpref = min(L.mpref, L.sum + R.mpref);
  res.msuf = min(R.msuf, R.sum + L.msuf);
  res.msub = min(min(L.msub, R.msub), L.msuf + R.mpref);
  return res;
}

void build(int idx, int l, int r) {
  if (l == r) {
    int v = arr[l];
    seg[idx].sum = seg[idx].mpref = seg[idx].msuf = seg[idx].msub = v;
    return;
  }
  int mid = (l+r) >> 1;
  build(idx<<1, l, mid);
  build(idx<<1|1, mid+1, r);
  seg[idx] = mergeNode(seg[idx<<1], seg[idx<<1|1]);
}

void point_update(int idx, int l, int r, int pos, int val) {
  if (l == r) {
    seg[idx].sum = seg[idx].mpref = seg[idx].msuf = seg[idx].msub = val;
    return;
  }
  int mid = (l+r) >> 1;
  if (pos <= mid) point_update(idx<<1, l, mid, pos, val);
  else point_update(idx<<1|1, mid+1, r, pos, val);
  seg[idx] = mergeNode(seg[idx<<1], seg[idx<<1|1]);
}

Node query_node(int idx, int l, int r, int ql, int qr) {
  if (ql > r || qr < l) return Node(0, INF, INF, INF);
  if (ql <= l && r <= qr) return seg[idx];
  int mid = (l+r) >> 1;
  Node L = query_node(idx<<1, l, mid, ql, qr);
  Node R = query_node(idx<<1|1, mid+1, r, ql, qr);
  return mergeNode(L, R);
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int q;
  cin >> N >> q;
  arr.assign(N+1, 0);
  rep(i, 1, N+1) cin >> arr[i];
  seg.assign(4*N+5, Node());
  build(1, 1, N);
  while (q--) {
    int type;
    cin >> type;
    if (type == 2) {
      int i, x;
      cin >> i >> x;
      point_update(1, 1, N, i, x);
    } else if (type == 1) {
      int l, r, H;
      cin >> l >> r >> H;
      int t = (H+9)/10;
      int cur = H;
      auto final_from_x = [&](int X) -> int {
        int add = min(0ll, X);
        int res = H + add;
        return res;
      };
      if (l > 1) {
        Node pref = query_node(1, 1, N, 1, l-1);
        if (pref.msub <= -H) {
          cout << 0 << '\n';
          continue;
        }
        cur = final_from_x(pref.msuf);
      }
      if (cur <= t) {
        cur = t;
        if (r < N) {
          int d2 = cur - H;
          Node suf = query_node(1, 1, N, r+1, N);
          int msb2 = min(d2, min(suf.msub, d2 + suf.mpref));
          if (msb2 <= -H) {
            cout << 0 << '\n';
          } else {
            int msfb2 = min(d2 + suf.sum, suf.msuf);
            int finalh = final_from_x(msfb2);
            if (finalh <= 0) cout << 0 << '\n';
            else cout << finalh << '\n';
          }
        } else {
          cout << cur << '\n';
        }
        continue;
      }
      Node mid = query_node(1, 1, N, l, r);
      int d = cur - H;
      int msbb = min(d, min(mid.msub, d + mid.mpref));
      if (msbb <= t - H) cur = t;
      else {
        int msfb = min(d + mid.sum, mid.msuf);
        cur = final_from_x(msfb);
      }
      if (r < N) {
        Node suf = query_node(1, 1, N, r+1, N);
        int d2 = cur - H;
        int msb2 = min(d2, min(suf.msub, d2 + suf.mpref));
        if (msb2 <= -H) {
          cout << 0 << '\n';
        } else {
          int msfb2 = min(d2 + suf.sum, suf.msuf);
          int finalh = final_from_x(msfb2);
          if (finalh <= 0) cout << 0 << '\n';
          else cout << finalh << '\n';
        }
      } else {
        if (cur <= 0) cout << 0 << '\n';
        else cout << cur << '\n';
      }
    }
  }
}