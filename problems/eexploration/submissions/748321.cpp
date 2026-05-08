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

const int MAX = 5e5+5;

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, K, A, B, C;
  cin >> N >> K;
  vv<int> adj(MAX);
  queue<pii> q;
  vc<bool> vis(MAX);
  pii cur;
  q.emplace(K, 1);
  rep(i, 1, N) {
    cin >> A >> B >> C;
    rep(j, A, B+1) {
      if (j - C < 1 || j - C > MAX-5) continue;
      adj[j].pb(j-C);
    }
  }
  cin >> A >> B >> C;
  mxto(A, C+1);
  while (sz(q)) {
    cur = q.front();
    q.pop();
    if (A <= cur.fr && cur.fr <= B) {
      cout << cur.sc;
      return 0;
    }
    for (int x : adj[cur.fr]) {
      if (vis[x]) continue;
      vis[x] = 1;
      q.emplace(x, cur.sc+1);
    }
  }
  cout << -1;
}