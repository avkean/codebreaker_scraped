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

int N, M;
vc<string> grid;
vv<int> comp;
vc<int> comp_size;
int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};

bool inGrid(int x, int y) {
  return x >= 0 && x < N && y >= 0 && y < M;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N >> M;
  grid.resize(N);
  rep(i, 0, N) cin >> grid[i];
  comp.assign(N, vc<int> (M, -1));
  int comp_id = 0;
  rep(i, 0, N) rep(j, 0, M) {
    if (grid[i][j] == '.' && comp[i][j] == -1) {
      queue<pii> q;
      q.emplace(i, j);
      comp[i][j] = comp_id;
      int size = 1;
      while (sz(q)) {
        auto [x, y] = q.front();
        q.pop();
        rep(d, 0, 4) {
          int nx = x + dx[d], ny = y + dy[d];
          if (inGrid(nx, ny) && grid[nx][ny] == '.' && comp[nx][ny] == -1) {
            comp[nx][ny] = comp_id;
            q.emplace(nx, ny);
            size++;
          }
        }
      }
      comp_size.pb(size);
      comp_id++;
    }
  }
  int sx = -1, sy = -1;
  rep(i, 0, N) rep(j, 0, M) if (grid[i][j] == 'R') {
    sx = i;
    sy = j;
    break;
  }
  vv<bool> flooded(N, vc<bool>(M, 0));
  queue<pii> q;
  q.emplace(sx, sy);
  flooded[sx][sy] = 1;
  int tot_flooded = 1;
  set<int> walls_to_check;
  while (sz(q)) {
    auto [x, y] = q.front();
    q.pop();
    rep(d, 0, 4) {
      int nx = x + dx[d], ny = y + dy[d];
      if (!inGrid(nx, ny)) continue;
      if (grid[nx][ny] == '.' && !flooded[nx][ny]) {
        flooded[nx][ny] = 1;
        q.emplace(nx, ny);
        tot_flooded++;
      }
      if (grid[nx][ny] == 'X') walls_to_check.insert(nx*M+ny);
    }
  }
  int max_flood = tot_flooded;
  for (int wall : walls_to_check) {
    int wx = wall / M;
    int wy = wall % M;
    set<int> touched_comps;
    rep(d, 0, 4) {
      int nx = wx + dx[d], ny = wy + dy[d];
      if (inGrid(nx, ny) && flooded[nx][ny]) continue;
      if (inGrid(nx, ny) && grid[nx][ny] == '.') {
        touched_comps.insert(comp[nx][ny]);
      }
    }
    int gain = 1;
    for (int c : touched_comps) gain += comp_size[c];
    mxto(max_flood, tot_flooded + gain);
  }
  cout << max_flood;
}