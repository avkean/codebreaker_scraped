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

struct Line {
  ld m, c;
  Line(): m(1e18L), c(0) {}
  Line(ld _m, ld _c): m(_m), c(_c) {}
  inline ld value(ll x) const {
    return (ld)x / m + c;
  }
};

struct Node {
  ll l, r, mid;
  Line line;
  Node *left, *right;
  Node(ll _l, ll _r): l(_l), r(_r), mid((l+r) >> 1), line(), left(0), right(0) {}
  inline void expand() {
    if (!left) {
      left = new Node(l, mid);
      right = new Node(mid+1, r);
    }
  }
  void add_line(Line newLine) {
    if (newLine.value(l) > line.value(l)) swap(newLine, line);
    if (line.value(r) >= newLine.value(r)) return;
    if (l == r) return;
    expand();
    if (line.value(mid) > newLine.value(mid)) right->add_line(newLine);
    else {
      swap(line, newLine);
      left->add_line(newLine);
    }
  }
  ld query(ll x) const {
    ld res = line.value(x);
    if (l == r || !left) return res;
    if (x <= mid) return max(res, left->query(x));
    return max(res, right->query(x));
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  const ll X_MIN = 0, X_MAX = 1000000005ll;
  Node *root = new Node(X_MIN, X_MAX);
  int n;
  cin >> n;
  ll best = 0;
  for (int i = 0; i < n; ++i) {
    ll a;
    cin >> a;
    ll dp = (ll)root->query(a);
    mxto(best, dp);
    root->add_line(Line((ld)a, (ld)dp));
    cout << best << ' ';
  }
}