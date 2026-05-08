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

struct Node {
  int len;
  int pref1, suff1, best1;
  int pref0, suff0, best0;
  bool flip;
  Node(int v = 0) {
    len = 1;
    if (v == 1) {
      pref1 = suff1 = best1 = 1;
      pref0 = suff0 = best0 = 0;
    } else {
      pref1 = suff1 = best1 = 0;
      pref0 = suff0 = best0 = 1;
    }
    flip = 0;
  }
};

Node mergeNode(const Node &L, const Node &R) {
  Node res;
  res.len = L.len + R.len;
  res.pref1 = (L.pref1 == L.len ? L.len + R.pref1 : L.pref1);
  res.suff1 = (R.suff1 == R.len ? R.len + L.suff1 : R.suff1);
  res.best1 = max({L.best1, R.best1, L.suff1 + R.pref1});
  res.pref0 = (L.pref0 == L.len ? L.len + R.pref0 : L.pref0);
  res.suff0 = (R.suff0 == R.len ? R.len + L.suff0 : R.suff0);
  res.best0 = max({L.best0, R.best0, L.suff0 + R.pref0});
  res.flip = 0;
  return res;
}

void applyFlip(Node &x) {
  swap(x.pref1, x.pref0);
  swap(x.suff1, x.suff0);
  swap(x.best1, x.best0);
  x.flip ^= 1;
}

const int MAXN = 2e6+5;
Node seg[MAXN];
string S;
int N, Q;

void build(int idx, int l, int r) {
  if (l == r) {
    seg[idx] = Node(S[l-1]-'0');
    return;
  }
  int mid = (l+r) >> 1;
  build(idx*2, l, mid);
  build(idx*2+1, mid+1, r);
  seg[idx] = mergeNode(seg[idx*2], seg[idx*2+1]);
}

void push(int idx) {
  if (seg[idx].flip) {
    applyFlip(seg[idx*2]);
    applyFlip(seg[idx*2+1]);
    seg[idx].flip = 0;
  }
}

void update(int idx, int l, int r, int ql, int qr) {
  if (qr < l || r < ql) return;
  if (ql <= l && r <= qr) {
    applyFlip(seg[idx]);
    return;
  }
  push(idx);
  int mid = (l+r) >> 1;
  update(idx*2, l, mid, ql, qr);
  update(idx*2+1, mid+1, r, ql, qr);
  seg[idx] = mergeNode(seg[idx*2], seg[idx*2+1]);
}

Node query(int idx, int l, int r, int ql, int qr) {
  if (qr < l || r < ql) {
    Node empty;
    empty.len = empty.pref1 = empty.suff1 = empty.best1 = empty.pref0 = empty.suff0 = empty.best0 = 0;
    empty.flip = 0;
    return empty;
  }
  if (ql <= l && r <= qr) return seg[idx];
  push(idx);
  int mid = (l+r) >> 1;
  Node L = query(idx*2, l, mid, ql, qr);
  Node R = query(idx*2+1, mid+1, r, ql, qr);
  if (L.len == 0) return R;
  if (R.len == 0) return L;
  return mergeNode(L, R);
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N >> Q;
  cin >> S;
  build(1, 1, N);
  while (Q--) {
    int t, l, r;
    cin >> t >> l >> r;
    if (t == 1) update(1, 1, N, l, r);
    else cout << query(1, 1, N, l, r).best1 << '\n';
  }
}