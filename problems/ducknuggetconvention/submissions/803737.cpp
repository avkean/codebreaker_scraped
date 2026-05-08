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

struct BIT {
  int n;
  vector<int> f;
  BIT(): n(0) {}
  BIT(int n_) { init(n_); }
  void init(int n_) { n = n_; f.assign(n+1, 0); }
  void add(int i, int delta) {
    for (; i <= n; i += i & -i) f[i] += delta;
  }
  int sum(int i) const {
    int s = 0;
    for (; i > 0; i -= i & -i) s += f[i];
    return s;
  }
  int range_sum(int l, int r) const {
    if (r < l) return 0;
    return sum(r) - sum(l-1);
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, Q;
  cin >> N >> Q;
  vector<int> A(N+1);
  for (int i = 1; i <= N; ++i) cin >> A[i];
  struct Query { int type, a, b, c; };
  vector<Query> queries;
  queries.reserve(Q);
  while (Q--) {
    int t;
    cin >> t;
    if (t == 1) {
      int l, r, k;
      cin >> l >> r >> k;
      queries.pb({1, l, r, k});
    } else {
      int i, k;
      cin >> i >> k;
      queries.pb({2, i, k, 0});
    }
  }
  vector<vector<int>> bitvals(N+1);
  auto add_val_to_bit = [&](int pos, int val) {
    for (int idx = pos; idx <= N; idx += idx & -idx) bitvals[idx].pb(val);
  };
  for (int pos = 1; pos <= N; ++pos) add_val_to_bit(pos, A[pos]);
  for (auto &qr : queries) {
    if (qr.type == 2) {
      int pos = qr.a;
      int newv = qr.b;
      add_val_to_bit(pos, newv);
    }
  }
  vector<BIT> innerBIT(N+1);
  for (int idx = 1; idx <= N; ++idx) {
    auto &vec = bitvals[idx];
    if (vec.empty()) continue;
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
    innerBIT[idx].init((int)vec.size());
  }
  auto inner_add = [&](int pos, int val, int delta) {
    for (int idx = pos; idx <= N; idx += idx & -idx) {
      auto &vec = bitvals[idx];
      if (vec.empty()) continue;
      int id = int(upper_bound(vec.begin(), vec.end(), val) - vec.begin());
      int id_exact = int(lower_bound(vec.begin(), vec.end(), val) - vec.begin()) + 1;
      if (id_exact <= (int)vec.size() && vec[id_exact-1] == val) innerBIT[idx].add(id_exact, delta);
    }
  };
  auto prefix_count = [&](int pos, int val) -> ll {
    ll res = 0;
    for (int idx = pos; idx > 0; idx -= idx & -idx) {
      auto &vec = bitvals[idx];
      if (vec.empty()) continue;
      int id = int(upper_bound(vec.begin(), vec.end(), val) - vec.begin());
      if (id > 0) res += innerBIT[idx].sum(id);
    }
    return res;
  };
  for (int pos = 1; pos <= N; ++pos) inner_add(pos, A[pos], 1);
  for (auto &qr : queries) {
    if (qr.type == 1) {
      int l = qr.a, r = qr.b, k = qr.c;
      ll ans = prefix_count(r, k) - prefix_count(l-1, k);
      cout << ans << '\n';
    } else {
      int pos = qr.a, newv = qr.b;
      inner_add(pos, A[pos], -1);
      inner_add(pos, newv, 1);
      A[pos] = newv;
    }
  }
} 