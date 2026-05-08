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
  int N;
  ll S;
  cin >> N >> S;
  vector<pair<ll, ll>> a(N);
  for (int i = 0; i < N; ++i) cin >> a[i].fr >> a[i].sc;
  sort(a.begin(), a.end());
  int l = 0, r = N-1;
  vector<ll> add(N, 0);
  int flag = -1;
  while (l <= r && a[l].fr < S && S < a[r].fr) {
    if (a[l].sc >= a[r].sc) {
      a[l].sc += a[r].sc;
      add[l] += add[r] + (flag != 1 ? (a[r].fr - a[l].fr) : 0);
      flag = 1;
      --r;
    } else {
      a[r].sc += a[l].sc;
      add[r] += add[l] + (flag != 0 ? (a[r].fr - a[l].fr) : 0);
      flag = 0;
      ++l;
    }
  }
  ll ans = 0;
  if (l <= r && a[l].fr > S) ans = add[r] + a[r].fr - S;
  else if (l <= r && a[r].fr < S) ans = add[l] + S - a[l].fr;
  cout << ans;
}