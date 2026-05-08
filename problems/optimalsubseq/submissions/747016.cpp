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

int ft[200005], n, q;

int ls(int x) {
  return (x & (-x));
}

void up(int p, int v) {
  for (; p <= n; p += ls(p)) ft[p] += v;
}

int query(int p) {
  int sum = 0;
  for (; p; p -= ls(p)) sum += ft[p];
  return sum;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  int orig[n];
  pii a[n];
  rep(i, 0, n) {
    cin >> orig[i];
    a[i] = {-orig[i], i+1};
  }
  sort(a, a+n);
  cin >> q;
  pair<pii, int> queries[q];
  rep(i, 0, q) {
    cin >> queries[i].fr.fr >> queries[i].fr.sc;
    queries[i].sc = i;
  }
  int ans[q];
  sort(queries, queries+q);
  int ptr = 0;
  rep(i, 0, n) {
    up(a[i].sc, 1);
    while (ptr < q && queries[ptr].fr.fr == i+1) {
      int lb = 1, ub = n, mid;
      while (lb < ub) {
        mid = (lb + ub) >> 1;
        if (query(mid) >= queries[ptr].fr.sc) ub = mid;
        else lb = mid+1;
      }
      ans[queries[ptr].sc] = orig[lb-1];
      ptr++;
    }
  }
  rep(i, 0, q) cout << ans[i] << '\n';
}