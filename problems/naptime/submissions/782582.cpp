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
#define all(x) x.begin(), x.end()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M, R, C;
  cin >> N >> M >> R >> C;
  vector<pair<int, int>> children(N);
  for (int i = 0; i < N; ++i) cin >> children[i].fr >> children[i].sc;
  vector<pair<int, int>> fans(M);
  for (int i = 0; i < M; ++i) {
    cin >> fans[i].fr >> fans[i].sc;
    fans[i].fr--;
    fans[i].sc--;
  }
  const int INF = 1e9;
  vector<int> dist(R*C, INF);
  queue<int> q;
  for (auto &f : fans) {
    int idx = f.fr * C + f.sc;
    dist[idx] = 0;
    q.push(idx);
  }
  int dr[4] = {1, -1, 0, 0};
  int dc[4] = {0, 0, 1, -1};
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    int r = u / C, c = u % C;
    for (int k = 0; k < 4; ++k) {
      int nr = r + dr[k], nc = c + dc[k];
      if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
      int v = nr * C + nc;
      if (dist[v] > dist[u] + 1) {
        dist[v] = dist[u] + 1;
        q.push(v);
      }
    }
  }
  unordered_map<int, int> cnt;
  for (int d : dist) cnt[d]++;
  set<int> available;
  for (auto &p : cnt) if (p.sc > 0) available.insert(p.fr);
  sort(all(children), [](auto &a, auto &b) {
    return a.sc < b.sc;
  });
  int ans = 0;
  for (auto &ch : children) {
    int L = ch.fr, U = ch.sc;
    auto it = available.lower_bound(L);
    if (it == available.end()) continue;
    if (*it > U) continue;
    ans++;
    cnt[*it]--;
    if (cnt[*it] == 0) available.erase(it);
  }
  cout << ans;
}