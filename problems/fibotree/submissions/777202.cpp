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

const int MOD = 998244353;

struct Mat {
  int a[2][2];
  Mat() { a[0][0] = a[1][1] = 1; a[0][1] = a[1][0] = 0; }
  Mat(int x00, int x01, int x10, int x11) {
    a[0][0] = x00; a[0][1] = x01;
    a[1][0] = x10; a[1][1] = x11;
  }
  static Mat identity() { return Mat(); }
  bool isIdentity() const {
    return a[0][0] == 1 && a[0][1] == 0 && a[1][0] == 0 && a[1][1] == 1;
  }
  Mat operator*(const Mat &o) const {
    Mat r;
    r.a[0][0] = (a[0][0] * o.a[0][0] + a[0][1] * o.a[1][0]) % MOD;
    r.a[0][1] = (a[0][0] * o.a[0][1] + a[0][1] * o.a[1][1]) % MOD;
    r.a[1][0] = (a[1][0] * o.a[0][0] + a[1][1] * o.a[1][0]) % MOD;
    r.a[1][1] = (a[1][0] * o.a[0][1] + a[1][1] * o.a[1][1]) % MOD;
    return r;
  }
  static Mat add(const Mat &x, const Mat &y) {
    Mat r;
    r.a[0][0] = (x.a[0][0] + y.a[0][0]) % MOD;
    r.a[0][1] = (x.a[0][1] + y.a[0][1]) % MOD;
    r.a[1][0] = (x.a[1][0] + y.a[1][0]) % MOD;
    r.a[1][1] = (x.a[1][1] + y.a[1][1]) % MOD;
    return r;
  }
};

const Mat FIB(1, 1, 1, 0);
const Mat FIB_INV(0, 1, 1, MOD-1);

Mat matPow(Mat base, int exp) {
  Mat r = Mat::identity();
  while (exp > 0) {
    if (exp & 1) r = r * base;
    base = base * base;
    exp >>= 1;
  }
  return r;
}

Mat fibStep(int v) {
  if (v == 0) return Mat::identity();
  if (v > 0) return matPow(FIB, v);
  return matPow(FIB_INV, -v);
}

struct Node {
  int L, R;
  Node *l, *r;
  Mat val, lazy;
  Node(int L, int R): L(L), R(R), l(nullptr), r(nullptr), lazy(Mat::identity()) {
    if (L == R) val = Mat::identity();
    else {
      int M = (L+R) >> 1;
      l = new Node(L, M);
      r = new Node(M+1, R);
      val = Mat::add(l->val, r->val);
    }
  }
  void push() {
    if (!lazy.isIdentity()) {
      if (l) {
        l->val = l->val * lazy;
        l->lazy = l->lazy * lazy;
        r->val = r->val * lazy;
        r->lazy = r->lazy * lazy;
      }
      lazy = Mat::identity();
    }
  }
  void update(int ql, int qr, const Mat &m) {
    if (qr < L || R < ql) return;
    if (ql <= L && R <= qr) {
      val = val * m;
      lazy = lazy * m;
      return;
    }
    push();
    l->update(ql, qr, m);
    r->update(ql, qr, m);
    val = Mat::add(l->val, r->val);
  }
  int query(int ql, int qr) {
    if (qr < L || R < ql) return 0;
    if (ql <= L && R <= qr) return val.a[0][1];
    push();
    return (l->query(ql, qr) + r->query(ql, qr)) % MOD;
  }
};

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, Q;
  cin >> N >> Q;
  Node *root = new Node(1, N);
  while (Q--) {
    int t;
    cin >> t;
    if (t == 1) {
      int l, r, v;
      cin >> l >> r >> v;
      root->update(l, r, fibStep(v));
    } else {
      int l, r;
      cin >> l >> r;
      cout << root->query(l, r) << '\n';
    }
  }
}