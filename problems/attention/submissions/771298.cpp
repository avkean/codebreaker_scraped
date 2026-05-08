#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int n, m;
vc<int> adj[19];
int dp[19][1<<19];
bitset<1<<19> counted;

int countpaths(int u, int start, int mask) {
  if (u == start && mask == 0) return 1;
  if (!(mask & (1 << u))) return 0;
  if (dp[u][mask] != -1) return dp[u][mask];
  int res = 0;
  for (int v : adj[u]) res += countpaths(v, start, mask ^ (1 << u));
  if (__builtin_popcount(mask) <= 2) mnto(res, 1ll);
  return dp[u][mask] = res;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n >> m;
  rep(i, 0, n) adj[i].clear();
  counted.reset();
  rep(i, 0, m) {
    int a, b;
    cin >> a >> b;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  int tot = 0;
  rep(start, 0, n) {
    setval(dp, -1);
    for (int mask = 0; mask < (1 << n); ++mask) {
      if (__builtin_popcount(mask) <= 2) continue;
      if (counted[mask]) continue;
      if (mask & (1 << start)) {
        tot += countpaths(start, start, mask);
        counted[mask] = 1;
      }
    }
  }
  cout << tot/2;
}