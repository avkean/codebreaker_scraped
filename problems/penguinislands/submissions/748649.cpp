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

const int INF = 1e15;

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, E;
  cin >> N >> E;
  vv<int> dist(N+1, vc<int>(N+1, INF));
  rep(i, 1, N+1) dist[i][i] = 0;
  rep(i, 0, E) {
    int u, v, w;
    cin >> u >> v >> w;
    dist[u][v] = w;
    dist[v][u] = w;
  }
  rep(k, 1, N+1)
    rep(i, 1, N+1)
      rep(j, 1, N+1)
        mnto(dist[i][j], dist[i][k]+dist[k][j]);
  vc<int> islands = {1, 2, 3, 4};
  int M = 4;
  int fullMask = (1 << M)-1;
  vv<int> dp(1<<M, vc<int>(N+1, INF));
  rep(i, 0, M) dp[1<<i][islands[i]] = 0;
  rep(mask, 1, fullMask+1) {
    rep(v, 1, N+1) {
      for (int sub = (mask-1)&mask; sub; sub = (sub-1)&mask) {
        int other = mask^sub;
        mnto(dp[mask][v], dp[sub][v]+dp[other][v]);
      }
    }
    rep(v, 1, N+1) rep(u, 1, N+1) {
      mnto(dp[mask][v], dp[mask][u]+dist[u][v]);
    }
  }
  int ans = INF;
  rep(v, 1, N+1) mnto(ans, dp[fullMask][v]);
  cout << ans;
}