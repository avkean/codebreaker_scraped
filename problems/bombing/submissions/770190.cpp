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

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, e, b;
  cin >> n >> e >> b;
  vv<int> adj(n+1);
  rep(i, 0, e) {
    int s, t;
    cin >> s >> t;
    adj[s].pb(t);
    adj[t].pb(s);
  }
  vc<int> best(n+1, -1);
  priority_queue<ii> pq;
  rep(i, 0, b) {
    int x, y;
    cin >> x >> y;
    int rem = y-1;
    if (rem > best[x]) {
      best[x] = rem;
      pq.push({rem, x});
    }
  }
  int damaged = 0;
  vc<char> marked(n+1, 0);
  while (sz(pq)) {
    auto [rem, u] = pq.top();
    pq.pop();
    if (rem != best[u]) continue;
    if (!marked[u]) {
      marked[u] = 1;
      damaged++;
    }
    if (rem == 0) continue;
    for (int v : adj[u]) {
      int newrem = rem-1;
      if (newrem > best[v]) {
        best[v] = newrem;
        pq.push({newrem, v});
      }
    }
  }
  cout << damaged;
}