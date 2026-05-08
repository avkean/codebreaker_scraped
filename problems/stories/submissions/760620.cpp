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

const int NEG = -(1ll << 60);

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vc<int> a(n), b(n);
  rep(i, 0, n) cin >> a[i];
  rep(i, 0, n) cin >> b[i];
  vc<int> dp(n, NEG);
  vv<int> start_at(n+1);
  dp[0] = 0;
  if (1 + b[0] < n) {
    int val = dp[0] + a[0] + 0;
    start_at[1+b[0]].pb(val);
  }
  priority_queue<int> pq;
  rep(j, 1, n) {
    for (int v : start_at[j]) pq.push(v);
    if (sz(pq)) dp[j] = pq.top()-j;
    else dp[j] = NEG;
    if (dp[j] < 0) continue;
    int nxt = j+1+b[j];
    if (nxt < n) {
      int val = dp[j] + a[j] + j;
      start_at[nxt].pb(val);
    }
  }
  cout << (dp[n-1] >= 0 ? dp[n-1]+a[n-1] : -1);
}