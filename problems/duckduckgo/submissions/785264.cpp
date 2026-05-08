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
  ll l[n];
  for (int i = 0; i < n; ++i) cin >> l[i];
  string S;
  cin >> S;
  ll ans = 0, lo = 0, energy = 0;
  bool swim = 0;
  for (int i = 0; i < n; ++i) {
    if (S[i] == 'G') {
      energy += l[i];
      lo += 2 * l[i];
      ans += 5 * l[i];
    } else if (S[i] == 'W') {
      energy += l[i];
      swim = 1;
      ans += 3 * l[i];
    } else {
      energy -= l[i];
      ans += l[i];
      if (energy < 0) {
        ans -= (swim ? 3 : 5) * energy;
        energy = 0;
      }
    }
    mnto(lo, energy);
  }
  cout << ans - lo - energy;
}