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

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q, m;
  cin >> n >> q >> m;
  vc<int> start(n), b(q);
  rep(i, 0, n) cin >> start[i];
  rep(i, 0, q) cin >> b[i];
  vc<bool> reachable(m, 0);
  for (int x : start) reachable[x] = 1;
  rep(i, 0, q) {
    vc<bool> new_reachable(m, 0);
    rep(pos, 0, m) {
      if (!reachable[pos]) continue;
      int cw = (pos + b[i]) % m;
      int ccw = (pos - b[i] + m) % m;
      new_reachable[cw] = 1;
      new_reachable[ccw] = 1;
    }
    reachable = new_reachable;
  }
  int count = 0;
  rep(i, 0, m) if (reachable[i]) count++;
  cout << count;
}