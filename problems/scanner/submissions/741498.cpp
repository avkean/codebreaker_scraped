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
#define vc vector
#define dq deque
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

const int INF = 1e9;

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, c;
  cin >> n >> c;
  vc<string> config(c);
  rep(i, 0, c) cin >> config[i];
  vc<int> dp(c, INF), newdp(c, INF);
  rep(j, 0, c) if (config[j][0] == '1') dp[j] = 0;
  rep(item, 1, n) {
    vc<int> bestL(c, INF), bestR(c, INF);
    bestL[0] = dp[0];
    rep(j, 1, c) bestL[j] = min(bestL[j-1]+1, dp[j]);
    bestR[c-1] = dp[c-1];
    rep(j, c-2, -1) bestR[j] = min(bestR[j+1]+1, dp[j]);
    rep(j, 0, c) {
      if (config[j][item] == '1') newdp[j] = min(bestL[j], bestR[j]);
      else newdp[j] = INF;
    }
    dp.swap(newdp);
  }
  cout << *min_element(all(dp));
}