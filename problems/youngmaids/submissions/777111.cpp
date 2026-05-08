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

const int INF = 1e9+7;

struct Seg {
  int n, size;
  vc<ii> t;
  Seg(): n(0), size(0) {}
  void init(int _n) {
    n = _n;
    size = 1;
    while (size < n) size <<= 1;
    t.assign(2*size, {INF, -1});
  }
  void set_base(int idx, ii v) { t[size+idx] = v; }
  void build() {
    for (int i = size-1; i >= 1; --i) t[i] = min(t[i<<1], t[i<<1|1]);
  }
  void update(int idx, ii v) {
    int i = size + idx; t[i] = v; i >>= 1;
    while (i) { t[i] = min(t[i<<1], t[i<<1|1]); i >>= 1; }
  }
  ii query(int l, int r) {
    if (l > r) return {INF, -1};
    l += size; r += size;
    ii res = {INF, -1};
    while (l <= r) {
      if (l & 1) mnto(res, t[l++]);
      if (!(r & 1)) mnto(res, t[r--]);
      l >>= 1; r >>= 1;
    }
    return res;
  }
};

struct Node {
  int a, b, l, r, ia, ib;
  bool operator<(Node const &o) const {
    if (a != o.a) return a > o.a;
    return b > o.b;
  }
};

vc<int> arr;
Seg segE, segO;

bool mniv(int l, int r, Node &res) {
  if (r-l < 1) return 0;
  if ((l & 1) == 0) {
    auto p1 = segE.query(l, r);
    if (p1.fr == INF) return 0;
    auto p2 = segO.query(p1.sc+1, r);
    if (p2.fr == INF) return 0;
    res.a = p1.fr; res.ia = p1.sc;
    res.b = p2.fr; res.ib = p2.sc;
  } else {
    auto p1 = segO.query(l, r);
    if (p1.fr == INF) return 0;
    auto p2 = segE.query(p1.sc + 1, r);
    if (p2.fr == INF) return 0;
    res.a = p1.fr; res.ia = p1.sc;
    res.b = p2.fr; res.ib = p2.sc;
  }
  res.l = l; res.r = r;
  return 1;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  arr.assign(N, 0);
  rep(i, 0, N) cin >> arr[i];
  segE.init(N); segO.init(N);
  rep(i, 0, N) {
    if ((i & 1) == 0) segE.set_base(i, {arr[i], i});
    else segE.set_base(i, {INF, -1});
    if ((i & 1) == 1) segO.set_base(i, {arr[i], i});
    else segO.set_base(i, {INF, -1});
  }
  segE.build(); segO.build();
  priority_queue<Node> pq;
  Node root;
  if (mniv(0, N-1, root)) pq.push(root);
  vc<int> out; out.reserve(N);
  while (sz(pq)) {
    Node cur = pq.top(); pq.pop();
    out.pb(cur.a);
    out.pb(cur.b);
    segE.update(cur.ia, {INF, -1});
    segO.update(cur.ia, {INF, -1});
    segE.update(cur.ib, {INF, -1});
    segO.update(cur.ib, {INF, -1});
    Node tmp;
    if (mniv(cur.l, cur.ia-1, tmp)) pq.push(tmp);
    if (mniv(cur.ia+1, cur.ib-1, tmp)) pq.push(tmp);
    if (mniv(cur.ib+1, cur.r, tmp)) pq.push(tmp);
  }
  for (int i = 0; i < sz(out); ++i) cout << out[i] << ' ';
}