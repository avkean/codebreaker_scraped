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

struct Fenwick {
  int n;
  vector<ll> bit1, bit2;
  Fenwick(int n): n(n), bit1(n+1), bit2(n+1) {}
  void add(vector<ll> &bit, int i, ll v) {
    for (; i <= n; i += i & -i) bit[i] += v;
  }
  ll sum(const vector<ll> &bit, int i) const {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
  }
  void range_add(int l, int r, ll v) {
    add(bit1, l, v);
    add(bit1, r+1, -v);
    add(bit2, l, v*(l-1));
    add(bit2, r+1, -v*r);
  }
  ll prefix_sum(int i) const {
    return sum(bit1, i) * i - sum(bit2, i);
  }
  ll range_sum(int l, int r) const {
    return prefix_sum(r) - prefix_sum(l-1);
  }
};

const int MAXC = 1e5+5;
vector<int> g[MAXC];
int tin[MAXC], tout[MAXC], rev[MAXC], timer = 0;

void dfs(int u, int p) {
  tin[u] = ++timer;
  rev[timer] = u;
  for (int v : g[u]) {
    if (v == p) continue;
    dfs(v, u);
  }
  tout[u] = timer;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, Q;
  cin >> N >> Q;
  for (int i = 1; i < N; ++i) {
    int a, b;
    cin >> a >> b;
    g[a].pb(b);
    g[b].pb(a);
  }
  dfs(1, 0);
  Fenwick fw(N);
  vector<set<int>> active(MAXC);
  while (Q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int x, c;
      cin >> x >> c;
      int L = tin[x], R = tout[x];
      auto &S = active[c];
      auto it = S.lower_bound(L);
      while (it != S.end()) {
        int node = rev[*it];
        if (tin[node] > R) break;
        fw.range_add(tin[node], tout[node], -1);
        it = S.erase(it);
      }
      if (it != S.begin()) {
        auto pit = prev(it);
        int pnode = rev[*pit];
        if (tout[pnode] >= R) continue;
      }
      S.insert(L);
      fw.range_add(L, R, 1);
    } else {
      int x;
      cin >> x;
      cout << fw.range_sum(tin[x], tout[x]) << '\n';
    }
  }
}