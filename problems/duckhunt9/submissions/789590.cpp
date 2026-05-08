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

ll arr[100005];

struct node {
  int s, e, m;
  node *l, *r;
  ll mn, val, lazy;
  node(int S, int E) {
    s = S; e = E; m = (s+e) >> 1;
    if (s != e) {
      l = new node(s, m);
      r = new node(m+1, e);
    }
    mn = val = lazy = 0;
  }
  void prop() {
    if (s == e) return;
    l->mn += lazy;
    l->val += lazy*(m-s);
    l->lazy += lazy;
    r->mn += lazy;
    r->val += lazy*(e-m-1);
    r->lazy += lazy;
    lazy = 0;
  }
  pair<ll, ll> bs(ll X) {
    if (s == e) return {s, 0};
    prop();
    pair<ll, ll> ret;
    if (r->mn < X) {
      pair<ll, ll> lol = r->bs(X);
      ret.fr = lol.fr;
      ret.sc = lol.sc + val - r->val;
    } else ret = l->bs(X);
    return ret;
  }
  void update(ll S, ll E, ll V) {
    if (S <= s && e <= E) {
      mn += V;
      val += V * (e-s);
      lazy += V;
      return;
    }
    prop();
    if (E <= m) l->update(S, E, V);
    else if (S > m) r->update(S, E, V);
    else l->update(S, m, V), r->update(m+1, E, V);
    mn = min(l->mn, r->mn);
    pair<ll, ll> lol = l->bs(r->mn);
    val = lol.sc + r->val + r->mn * (m - lol.fr + 1);
  }
} *root;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q;
  cin >> n >> q;
  root = new node(1, n+1);
  ll tot = 0;
  for (int i = 1; i <= n; ++i) {
    cin >> arr[i];
    tot += (ll)i * arr[i];
    root->update(1, i, arr[i]);
  }
  cout << tot - root->val << '\n';
  while (q--) {
    int i;
    ll x;
    cin >> i >> x;
    root->update(1, i, x-arr[i]);
    tot += (ll)i * (x - arr[i]);
    arr[i] = x;
    cout << tot - root->val << '\n';
  }
}