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
  int r, c;
  cin >> r >> c;
  vv<int> grid(r+2, vc<int>(c+2, 0)), dp(r+2, vc<int>(c+2, 0));
  int maxside = 0;
  queue<ii> q;
  for (int step = 1; step <= r * c; ++step) {
    int x, y;
    cin >> x >> y;
    grid[x][y] = 1;
    int nv = 1 + min({dp[x-1][y], dp[x][y-1], dp[x-1][y-1]});
    if (nv > dp[x][y]) {
      dp[x][y] = nv;
      q.push({x, y});
      mxto(maxside, nv);
    }
    while (sz(q)) {
      auto [i, j] = q.front();
      q.pop();
      for (auto [ni, nj] : vc<ii> {{i+1, j}, {i, j+1}, {i+1, j+1}}) {
        if (ni > r || nj > c) continue;
        if (!grid[ni][nj]) continue;
        int cand = 1 + min({dp[ni-1][nj], dp[ni][nj-1], dp[ni-1][nj-1]});
        if (cand <= dp[ni][nj]) continue;
        dp[ni][nj] = cand;
        q.push({ni, nj});
        mxto(maxside, cand);
      }
    }
    cout << maxside * maxside << '\n';
  }
}