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

const int MAXN = 1e6+5;

int n;
vc<int> adj[MAXN];
int b[MAXN], dp[MAXN][2];
bool choose[MAXN];

void dfs(int u, int p) {
  dp[u][1] = b[u];
  dp[u][0] = 0;
  for (int v : adj[u]) {
    if (v == p) continue;
    dfs(v, u);
    dp[u][1] += dp[v][0];
    dp[u][0] += max(dp[v][0], dp[v][1]);
  }
}

void collect(int u, int p, bool parentchosen, vc<int> &res) {
  bool take = 0;
  if (!parentchosen && dp[u][1] >= dp[u][0]) {
    take = 1;
    res.pb(u);
  }
  for (int v : adj[u]) {
    if (v == p) continue;
    collect(v, u, take, res);
  }
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  rep(i, 1, n) {
    int a, b;
    cin >> a >> b;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  rep(i, 0, n) cin >> b[i];
  dfs(0, -1);
  int maxhappiness = max(dp[0][0], dp[0][1]);
  cout << maxhappiness << '\n';
  vc<int> res;
  collect(0, -1, 0, res);
  cout << sz(res) << '\n';
  rep(i, 0, sz(res)) cout << res[i] << ' ';
}