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
  int n;
  cin >> n;
  vc<int> c(10);
  rep(i, 1, 10) cin >> c[i];
  int bd = 1, mc = c[1];
  rep(i, 2, 10) {
    if (c[i] <= mc) {
      mc = c[i];
      bd = i;
    }
  }
  int len = n/mc;
  if (len == 0) {
    cout << 0;
    return 0;
  }
  string result(len, '0');
  int remaining = n;
  rep(i, 0, len) rep(d, 9, 0) {
    if (remaining - c[d] >= (len - i - 1) * mc) {
      result[i] = '0' + d;
      remaining -= c[d];
      break;
    }
  }
  cout << result;
}