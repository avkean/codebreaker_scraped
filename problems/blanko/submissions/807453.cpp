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
  ll n, k;
  cin >> n >> k;
  string str;
  cin >> str;
  if (k == n-1) {
    ll res = LLONG_MAX / 2;
    for (int i = 0; i < n; ++i) mnto(res, (ll)(str[i] - '0'));
    cout << res;
    return 0;
  }
  string ans = "";
  pair<ll, ll> mn = {LLONG_MAX/2, -1};
  for (int i = 0; i <= k; ++i) {
    if (str[i] == '0') continue;
    if (str[i] - '0' < mn.fr) mn = {str[i] - '0', i};
  }
  k -= mn.sc;
  for (int i = mn.sc+1; i < n; ++i) {
    while (!ans.empty() && ans.back() > str[i] && k > 0) {
      ans.ppb();
      k--;
    }
    ans.pb(str[i]);
  }
  while (k > 0 && !ans.empty()) {
    ans.ppb();
    k--;
  }
  cout << mn.fr << ans;
}