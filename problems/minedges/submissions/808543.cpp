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

const int INF = 1e9;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int T;
  cin >> T;
  while (T--) {
    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N+1);
    for (int i = 0; i < M; ++i) {
      int x, y;
      cin >> x >> y;
      adj[x].pb(y);
      if (x != y) adj[y].pb(x);
    }
    vector<array<int, 2>> dist(N+1, {INF, INF});
    deque<pair<int, int>> q;
    dist[1][0] = 0;
    q.pb({1, 0});
    while (!q.empty()) {
      auto [v, p] = q.front();
      q.ppf();
      int d = dist[v][p];
      for (int to : adj[v]) {
        int np = p ^ 1;
        if (dist[to][np] > d+1) {
          dist[to][np] = d+1;
          q.pb({to, np});
        }
      }
    }
    vector<pair<int, int>> ab(N+1);
    bool anyboth = 0;
    for (int v = 1; v <= N; ++v) {
      int e = dist[v][0], o = dist[v][1];
      if (e > o) swap(e, o);
      ab[v] = {e, o};
      if (e < INF && o < INF) anyboth = 1;
    }
    if (!anyboth) {
      cout << (N-1) << '\n';
      continue;
    }
    vector<int> idx(N);
    for (int i = 0; i < N; ++i) idx[i] = i+1;
    sort(idx.begin(), idx.end(), [&](int i, int j) {
      ll si = 1ll * ab[i].fr + ab[i].sc;
      ll sj = 1ll * ab[j].fr + ab[j].sc;
      if (si != sj) return si < sj;
      if (ab[i].fr != ab[j].fr) return ab[i].fr < ab[j].fr;
      return i < j;
    });
    unordered_set<ll> seen;
    auto enc = [&](int a, int b) -> ll { return ((ll)a<<32) | (unsigned int)b; };
    ll ans = 0;
    int i = 0, t = 0;
    while (i < N) {
      int v = idx[i], a = ab[v].fr, b = ab[v].sc;
      int r = i;
      while (r < N && ab[idx[r]].fr == a && ab[idx[r]].sc == b) ++r;
      int s = r - i;
      bool hpp = seen.count(enc(a-1, b-1));
      if (t <= s) {
        if (i > 0) ans += s;
        if (!hpp) t = s;
      } else {
        if (i > 0) ans += t;
        t = s;
      }
      bool nia = 0;
      if (r < N) {
        int na = ab[idx[r]].fr, nb = ab[idx[r]].sc;
        if (na == a+1 && nb == b-1) nia = 1;
      }
      if (!nia) {
        if (a+1 == b) ans += (t+1) / 2;
        else ans += t;
        t = 0;
      }
      seen.insert(enc(a, b));
      i = r;
    }
    cout << ans << '\n';
  }
}