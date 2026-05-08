#include <bits/stdc++.h>
using namespace std;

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

struct Fenwick {
  int n;
  vector<ll> f;
  Fenwick(int n = 0): n(n), f(n+2, 0) {}
  void add(int i, ll delta) {
    for (; i <= n; i += i & -i) f[i] += delta;
  }
  ll sum(int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += f[i];
    return s;
  }
  void range_add(int l, int r, ll val) {
    if (l > r) return;
    add(l, val);
    if (r+1 <= n) add(r+1, -val);
  }
};

void dfs_euler(int root, const vector<vector<int>> &g, vector<int> &tin, vector<int> &tout, vector<int> &rev, int &timer) {
  tin[root] = ++timer;
  rev[timer] = root;
  for (int v : g[root]) dfs_euler(v, g, tin, tout, rev, timer);
  tout[root] = timer;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M;
  cin >> N >> M;
  vector<int> P(N+1), Q(N+1);
  int root_j = -1, root_i = -1;
  vector<vector<int>> children_j(N+1), children_i(N+1);
  for (int a = 1; a <= N; ++a) {
    int pa, qa;
    cin >> pa >> qa;
    P[a] = pa;
    Q[a] = qa;
    if (pa == 0) root_j = a;
    else children_j[pa].pb(a);
    if (qa == 0) root_i = a;
    else children_i[qa].pb(a);
  }
  vector<int> tin_j(N+1), tout_j(N+1), rev_j(N+1);
  vector<int> tin_i(N+1), tout_i(N+1), rev_i(N+1);
  int timer = 0;
  dfs_euler(root_j, children_j, tin_j, tout_j, rev_j, timer);
  timer = 0;
  dfs_euler(root_i, children_i, tin_i, tout_i, rev_i, timer);
  vector<vector<tuple<int, int, int>>> events(N+3);
  for (int b = 0; b < M; ++b) {
    int Rb, Sb;
    cin >> Rb >> Sb;
    int L_i = tin_i[Sb], R_i = tout_i[Sb];
    int L_j = tin_j[Rb], R_j = tout_j[Rb];
    events[L_i].pb({L_j, R_j, 1});
    if (R_i + 1 <= N) events[R_i+1].pb({L_j, R_j, -1});
  }
  Fenwick bit(N);
  vector<ll> answer(N+1, 0);
  for (int pos = 1; pos <= N; ++pos) {
    for (auto &t : events[pos]) {
      int lj, rj, delta;
      tie(lj, rj, delta) = t;
      bit.range_add(lj, rj, delta);
    }
    answer[rev_i[pos]] = bit.sum(tin_j[rev_i[pos]]);
  }
  for (int a = 1; a <= N; ++a) cout << answer[a] << '\n';
}