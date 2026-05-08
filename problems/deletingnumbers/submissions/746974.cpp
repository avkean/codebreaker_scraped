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
  int n;
  cin >> n;
  int a[n];
  rep(i, 0, n) cin >> a[i];
  queue<int> deletable, result;
  rep(i, n-1, -1) {
    if (a[i] % 2 == i % 2) deletable.push(a[i]);
    else {
      result.push(a[i]);
      while (sz(deletable)) {
        result.push(deletable.front());
        deletable.pop();
      }
    }
  }
  cout << sz(result) << '\n';
  while (sz(result)) {
    cout << result.front() << ' ';
    result.pop();
  }
}