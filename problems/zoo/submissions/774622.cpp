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

struct LiChao {
  struct Line {
    int m, b;
    Line (int _m = 0, int _b = LLONG_MAX): m(_m), b(_b) {}
    int get(int x) const { return m*x+b; }
  };
  struct Node {
    Line ln;
    Node *l, *r;
    Node(Line v): ln(v), l(nullptr), r(nullptr) {}
  };
  int L, R;
  Node *root;
  LiChao(int l, int r): L(l), R(r) {
    root = new Node(Line(0, LLONG_MAX));
  }
  void add_line(Line nw, int l, int r, Node *&nd) {
    if (!nd) { nd = new Node(nw); return; }
    int mid = (l+r) >> 1;
    bool lb = nw.get(l) < nd->ln.get(l);
    bool mb = nw.get(mid) < nd->ln.get(mid);
    if (mb) swap(nw, nd->ln);
    if (r-l == 1) return;
    if (lb != mb) add_line(nw, l, mid, nd->l);
    else add_line(nw, mid, r, nd->r);
  }
  void add_line(int m, int b) {
    add_line(Line(m, b), L, R, root);
  }
  int query(int x, int l, int r, Node *nd) const {
    if (!nd) return LLONG_MAX;
    int res = nd->ln.get(x);
    if (r-l == 1) return res;
    int mid = (l+r) >> 1;
    if (x < mid) return min(res, query(x, l, mid, nd->l));
    else return min(res, query(x, mid, r, nd->r));
  }
  int query(int x) const {
    return query(x, L, R, root);
  }
};

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, k;
  cin >> n >> k;
  vc<ii> a(n);
  rep(i, 0, n) cin >> a[i].fr >> a[i].sc;
  sort(all(a));
  vc<int> sumc(n), sumch(n), dp(n);
  sumc[0] = a[0].sc;
  sumch[0] = a[0].fr * a[0].sc;
  rep(i, 1, n) {
    sumc[i] = sumc[i-1] + a[i].sc;
    sumch[i] = sumch[i-1] + a[i].fr * a[i].sc;
  }
  LiChao lichao(0, 1000001);
  lichao.add_line(0, 0);
  rep(j, 0, n) {
    int hj = a[j].fr;
    int best = lichao.query(hj);
    int base = k + hj * sumc[j] - sumch[j];
    dp[j] = base + best;
    int m = -sumc[j];
    int b = dp[j] + sumch[j];
    lichao.add_line(m, b);
  }
  cout << dp[n-1];
}