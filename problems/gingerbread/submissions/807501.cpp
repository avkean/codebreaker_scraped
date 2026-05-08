#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; ++i) cin >> a[i];
  int g = 0;
  for (int x : a) g = std::gcd(g, x);
  if (g == 1) {
    cout << 0;
    return 0;
  }
  if (n >= 8) {
    cout << 1;
    return 0;
  }
  const int RMAX = 11;
  bool found = 0;
  for (int r = 1; r <= RMAX && !found; ++r) {
    function<void(int, int, int)> dfs = [&](int pos, int rem, int cur_g) {
      if (found) return;
      if (pos == n) {
        if (rem == 0 && cur_g == 1) found = 1;
        return;
      }
      if (pos == n-1) {
        int val = a[pos] + rem;
        int ng = std::gcd(cur_g, val);
        if (ng == 1) found = 1;
        return;
      }
      for (int x = 0; x <= rem && !found; ++x) {
        int val = a[pos] + x;
        int ng = std::gcd(cur_g, val);
        dfs(pos+1, rem-x, ng);
      }
    };
    dfs(0, r, 0);
    if (found) {
      cout << r;
      return 0;
    }
  }
  cout << RMAX;
}