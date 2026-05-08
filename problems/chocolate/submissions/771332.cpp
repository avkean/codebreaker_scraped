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

const int INF = 1e15;

//dp[i][j][k] = Minimum effort using first i pieces, j pieces chosen for first half, last piece taken?

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  int half = n>>1;
  int a[n], dp[2][half+1][2];
  rep(i, 1, n) cin >> a[i];
  rep(i, 0, n+1) rep(j, 0, half+1) {
    if (!i) {
      if (j) dp[i][j][0] = dp[i][j][1] = INF;
      else dp[i][j][0] = dp[i][j][1] = 0;
    } else {
      dp[i%2][j][0] = (j ? min(dp[(i-1)%2][j-1][0], dp[(i-1)%2][j-1][1]+a[i-1]) : INF);
      dp[i%2][j][1] = min(dp[(i-1)%2][j][0]+a[i-1], dp[(i-1)%2][j][1]);
    }
  }
  cout << min(dp[n%2][half][0], dp[n%2][half][1]);
}