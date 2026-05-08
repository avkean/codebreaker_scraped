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

deque<ll> V;
deque<pair<ll, int>> mono;

ll sum = 0;
ll isum = 0;;
ll monosum = 0;
ll offset = 0;

void add(ll x) {
  int cnt = 1;
  while (!mono.empty() && mono.back().fr >= x) {
    cnt += mono.back().sc;
    monosum -= mono.back().fr * mono.back().sc;
    mono.ppb();
  }
  mono.pb({x, cnt});
  monosum += x * cnt;
}

void push_back(ll x) {
  offset += x;
  add(-offset);
  V.pb(x);
  sum += x;
  isum += (ll)V.size() * x;
}

void pop_front() {
  isum -= sum;
  sum -= V.front();
  monosum -= mono.front().fr;
  mono.front().sc--;
  if (mono.front().sc == 0) mono.ppf();
  V.ppf();
}

ll query() {
  ll ans = monosum + (ll)V.size() * offset - mono.front().fr;
  return isum - ans;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, Q;
  ll x;
  cin >> N >> Q;
  add(0);
  for (int i = 0; i < N; ++i) {
    cin >> x;
    pb(x);
  }
  cout << query() << '\n';
  while (Q--) {
    int t;
    cin >> t;
    if (t == 1) ppf();
    else {
      cin >> x;
      pb(x);
    }
    cout << query() << '\n';
  }
}