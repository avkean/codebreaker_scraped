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
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define pq priority_queue
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define dq deque
#define umap unordered_map
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int dp[16][140];

int memo(int x, int sm) {
  string s = to_string(x);
  int cur = 0;
  int res = 0;
  int k = sz(s);
  rep(i, 0, k) {
    rep(j, 0, s[i]-'0') {
      int ncur = cur+j;
      if (ncur <= sm) res += dp[k-i-1][sm-ncur];
    }
    cur += s[i] - '0';
  }
  return res;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int a, b, s;
  cin >> a >> b >> s;
  setval(dp[0], 0);
  dp[0][0] = 1;
  rep(i, 1, 16) rep(j, 0, 136) {
    dp[i][j] = 0;
    rep(k, 0, 10) if (j >= k)
      dp[i][j] += dp[i-1][j-k];
  }
  cout << memo(b+1, s) - memo(a, s) << '\n';
  int l = a, r = b, x = memo(a, s);
  while (l < r) {
    int m = (l + r) >> 1;
    if (memo(m+1, s) > memo(a, s)) r = m;
    else l = m+1;
  }
  cout << l;
}