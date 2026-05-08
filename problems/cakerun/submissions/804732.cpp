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

struct Interval {
  int l, r;
  ll c;
};

struct Cmp {
  bool operator()(const Interval& a, const Interval& b) const {
    return a.l < b.l;
  }
};

struct ItCmp {
  bool operator()(const set<Interval>::iterator& a, const set<Interval>::iterator& b) const {
    return a->l < b->l;
  }
};

set<Interval, Cmp> all;
unordered_map<ll, set<set<Interval>::iterator, ItCmp>> byCost;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vector<ll> A(N+1);
  for (int i = 1; i <= N; ++i) cin >> A[i];
  for (int i = 1; i <= N; ) {
    int j = i;
    while (j <= N && A[j] == A[i]) j++;
    auto it = all.insert({i, j-1, A[i]}).fr;
    byCost[A[i]].insert(it);
    i = j;
  }
  int Q;
  cin >> Q;
  while (Q--) {
    int T, L, R;
    ll C;
    cin >> T >> L >> R >> C;
    if (T == 1) {
      auto itCost = byCost.find(C);
      if (itCost == byCost.end()) {
        cout << -1 << '\n';
        continue;
      }
      auto& s = itCost->sc;
      auto it = s.lower_bound(all.lower_bound({L, 0, 0}));
      if (it != s.begin()) --it;
      int ans = -1;
      while (it != s.end()) {
        auto iv = *it;
        if (iv->r < L) {
          ++it;
          continue;
        }
        if (iv->l > R) break;
        ans = max(L, iv->l);
        break;
      }
      cout << ans << '\n';
    } else {
      vector<Interval> toAdd;
      auto it = all.lower_bound({L, 0, 0});
      if (it != all.begin()) --it;
      while (it != all.end() && it->l <= R) {
        if (it->r < L) {
          ++it;
          continue;
        }
        auto cur = it++;
        byCost[cur->c].erase(cur);
        if (cur->l < L) toAdd.pb({cur->l, L-1, cur->c});
        if (cur->r > R) toAdd.pb({R+1, cur->r, cur->c});
        all.erase(cur);
      }
      toAdd.pb({L, R, C});
      for (auto& iv : toAdd) {
        auto pos = all.insert(iv).fr;
        byCost[iv.c].insert(pos);
      }
    }
  }
}