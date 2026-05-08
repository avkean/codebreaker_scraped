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

struct DSU {
  int n;
  vector<int> p, sz;
  DSU(int n = 0) { init(n); }
  void init(int n_) {
    n = n_;
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    sz.assign(n, 1);
  }
  int find(int x) {
    return p[x] == x ? x : p[x] = find(p[x]);
  }
  bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return 0;
    if (sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    return 1;
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int tc;
  cin >> tc;
  ll total_answer = 0;
  while (tc--) {
    ll l;
    int n;
    cin >> l >> n;
    vector<ll> r(n), c(n), h(n);
    for (int i = 0; i < n; ++i) cin >> r[i] >> c[i] >> h[i];
    if (n == 0) continue;
    DSU dsu(n);
    for (int i = 0; i < n; ++i) {
      for (int j = i+1; j < n; ++j) {
        ll dr = llabs(r[i]-r[j]);
        ll dc = llabs(c[i]-c[j]);
        ll d = max(dr, dc);
        if (d <= h[i] + h[j] + 1) dsu.unite(i, j);
      }
    }
    vector<char> seen(n, 0);
    int comps = 0;
    for (int i = 0; i < n; ++i) {
      int f = dsu.find(i);
      if (!seen[f]) { seen[f] = 1; ++comps; }
    }
    total_answer += comps;
  }
  cout << total_answer;
}