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

struct DSU {
  vector<int> p, sz;
  DSU(int n = 0) { init(n); }
  void init(int n) {
    p.assign(n, -1);
    sz.assign(n, 1);
  }
  int find(int x) {
    if (p[x] == -1) return x;
    return p[x] = find(p[x]);
  }
  int unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return a;
    if (sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    return a;
  }
  int size(int x) { return sz[find(x)]; }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int H, W;
  cin >> H >> W;
  vector<string> S(H);
  for (int i = 0; i < H; ++i) cin >> S[i];
  int m = H - 1;
  vector<vector<char>> D(m, vector<char>(W));
  for (int e = 0; e < m; ++e) for (int j = 0; j < W; ++j) D[e][j] = (S[e][j] != S[e+1][j]);
  vector<vector<int>> runEnd(m, vector<int>(W));
  for (int e = 0; e < m; ++e) {
    for (int j = W-1; j >= 0; --j) {
      if (j == W-1) runEnd[e][j] = W-1;
      else {
        if (D[e][j] == D[e][j+1]) runEnd[e][j] = runEnd[e][j+1];
        else runEnd[e][j] = j;
      }
    }
  }
  ll ans = 0;
  for (int L = 0; L < W; ++L) {
    vector<vector<int>> buckets(W);
    for (int e = 0; e < m; ++e) {
      int r = runEnd[e][L];
      buckets[r].pb(e);
    }
    DSU dsu(m);
    vector<char> active(m, 0);
    int maxSeg = 0;
    for (int R = W-1; R >= L; --R) {
      for (int e : buckets[R]) {
        active[e] = 1;
        if (e-1 >= 0 && active[e-1]) dsu.unite(e, e-1);
        if (e+1 < m && active[e+1]) dsu.unite(e, e+1);
        int root = dsu.find(e);
        mxto(maxSeg, dsu.sz[root]);
      }
      ll width = (ll)(R-L+1);
      ll height = (ll)(maxSeg+1);
      mxto(ans, width * height);
    }
  }
  cout << ans;
}