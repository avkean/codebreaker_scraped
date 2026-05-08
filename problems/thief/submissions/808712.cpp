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
  vector<pair<ll, ll>> v;
  v.reserve(n);
  for (int i = 0; i < n; ++i) {
    ll a, b;
    cin >> a >> b;
    v.emplace_back(a, b);
  }
  sort(v.begin(), v.end(), [](const pair<ll, ll> &x, const pair<ll, ll> &y) {
    if (x.fr != y.fr) return x.fr < y.fr;
    return x.sc < y.sc;
  });
  vector<ll> tails;
  for (auto &p : v) {
    ll x = -p.sc;
    auto it = lower_bound(tails.begin(), tails.end(), x);
    if (it == tails.end()) tails.pb(x);
    else *it = x;
  }
  cout << (int)tails.size();
}