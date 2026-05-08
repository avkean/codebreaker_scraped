#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#pragma GCC optimize("Ofast")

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

struct LiChao {
  struct Line {
    ll m, b;
    Line(ll _m = 0, ll _b = LLONG_MAX): m(_m), b(_b) {}
    ll value(ll x) const { return m * x + b; }
  };
  struct Node {
    Line line;
    Node *l = 0, *r = 0;
  };
  ll xmin, xmax;
  Node* root;
  LiChao(ll _xmin, ll _xmax): xmin(_xmin), xmax(_xmax) {
    root = new Node();
  }
  void addLine(Line newLine, ll l, ll r, Node*& node) {
    if (!node) {
      node = new Node();
      node->line = newLine;
      return;
    }
    ll mid = (l+r) >> 1;
    bool left = newLine.value(l) < node->line.value(l);
    bool middle = newLine.value(mid) < node->line.value(mid);
    if (middle) swap(node->line, newLine);
    if (r-l == 1) return;
    if (left != middle) addLine(newLine, l, mid, node->l);
    else addLine(newLine, mid, r, node->r);
  }
  void addLine(ll m, ll b) {
    addLine(Line(m, b), xmin, xmax, root);
  }
  ll query(ll x, ll l, ll r, Node* node) const {
    if (!node) return LLONG_MAX;
    ll res = node->line.value(x);
    if (r-l == 1) return res;
    ll mid = (l+r) >> 1;
    if (x < mid && node->l) mnto(res, query(x, l, mid, node->l));
    if (x >= mid && node->r) mnto(res, query(x, mid, r, node->r));
    return res;
  }
  ll query(ll x) const {
    return query(x, xmin, xmax, root);
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vector<ll> A(N+1), S(N+1), T(N+1);
  for (int i = 1; i <= N; ++i) {
    cin >> A[i];
    S[i] = S[i-1] + A[i];
    T[i] = T[i-1] + A[i] * i;
  }
  LiChao cht(-4e12, 4e12);
  cht.addLine(0, 0);
  ll ans = 0;
  for (int R = 1; R <= N; ++R) {
    ll best = cht.query(S[R]);
    ll cur = T[R] - best;
    mxto(ans, cur);
    ll m = R;
    ll b = T[R] - R * S[R];
    cht.addLine(m, b);
  }
  cout << max(0ll, ans);
}