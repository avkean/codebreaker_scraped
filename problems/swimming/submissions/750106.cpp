#include <bits/stdc++.h>
using namespace std;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define srtvc(a) sort(all(a))
#define bcsrtvc(a) sort(all(a), greater<__typeof__(a[0])>())
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define pq priority_queue
#define pii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define dq deque
#define stk stack
#define umap unordered_map
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

#define C(X, Y) ((X)*m + Y)
const int LIM = 1001;
const int SZ = LIM * LIM;

const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int n, m;
int parent[SZ];
pii l[SZ], r[SZ];
bool on[LIM][LIM];
int result;

int find(int u) {
  return (parent[u] < 0 ? u : parent[u] = find(parent[u]));
}

void unite(int u, int v) {
  u = find(u);
  v = find(v);
  if (u == v) return;
  if (parent[u] > parent[v]) swap(u, v);
  parent[u] += parent[v];
  parent[v] = u;
  mnto(l[u].fr, l[v].fr);
  mnto(l[u].sc, l[v].sc);
  mxto(r[u].fr, r[v].fr);
  mxto(r[u].sc, r[v].sc);
}

bool inGrid(int x, int y) {
  return !(x < 0 || y < 0 || x >= n || y >= m);
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n >> m;
  fill(parent, parent + n*m, -1);
  vc<iii> cells(n*m);
  rep(i, 0, n*m) {
    int h;
    cin >> h;
    int row = i/m, col = i%m;
    cells[i] = {h, row, col};
    l[i] = r[i] = {row, col};
  }
  srtvc(cells);
  for (int s = 0, t; s < n*m; s = t) {
    for (t = s; t < n*m && get<0>(cells[t]) == get<0>(cells[s]); ++t) {
      auto [h, i, j] = cells[t];
      on[i][j] = 1;
      rep(k, 0, 4) {
        int nx = i + dx[k], ny = j + dy[k];
        if (!inGrid(nx, ny) || !on[nx][ny]) continue;
        unite(C(i, j), C(nx, ny));
      }
    }
    set<int> unique_roots;
    rep(k, s, t) unique_roots.insert(find(C(get<1>(cells[k]), get<2>(cells[k]))));
    for (int u : unique_roots) {
      if (l[u].fr > 0 && l[u].sc > 0 && r[u].fr+1 < n && r[u].sc+1 < m) {
        int rows = r[u].fr - l[u].fr + 1;
        int cols = r[u].sc - l[u].sc + 1;
        if (rows * cols == -parent[u]) result++;
      }
    }
  }
  cout << result;
}