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

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, MAX = 0;
  cin >> n;
  vc<int> a(n);
  rep(i, 0, n) cin >> a[i], mxto(MAX, a[i]);
  vc<int> dp(MAX+1);
  dp[0] = 0;
  dp[1] = 1;
  rep(i, 2, MAX+1) {
    dp[i] = dp[i-1]+1;
    if (!(i%2)) mnto(dp[i], dp[i/2]+1);
    if (!(i%3)) mnto(dp[i], dp[i/3]+1);
  }
  rep(i, 0, n) cout << dp[a[i]] << '\n';
}