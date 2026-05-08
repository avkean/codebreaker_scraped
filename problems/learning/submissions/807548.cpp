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
  int n, x;
  cin >> n >> x;
  vector<ll> dp(x+1, 0);
  ll baseexp = 0;
  for (int i = 0; i < n; ++i) {
    ll l, w, t;
    cin >> l >> w >> t;
    baseexp += l;
    ll gain = w - l;
    for (int j = x; j >= t; --j) mxto(dp[j], dp[j-t] + gain);
  }
  ll bestextra = 0;
  for (int j = 0; j <= x; ++j) mxto(bestextra, dp[j]);
  cout << baseexp + bestextra;
}