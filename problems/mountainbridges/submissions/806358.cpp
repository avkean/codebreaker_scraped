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

const ll INF = (ll)9e18;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  ll X, Y, Z;
  cin >> N >> X >> Y >> Z;
  vector<ll> H(N+1);
  for (int i = 1; i <= N; ++i) cin >> H[i];
  vector<ll> P(N+1);
  P[0] = 0;
  for (int i = 1; i <= N; ++i) P[i] = P[i-1] + H[i];
  vector<int> prev_eq(N+1, -1), stk;
  stk.reserve(N);
  for (int i = 1; i <= N; ++i) {
    while (!stk.empty() && H[stk.back()] < H[i]) stk.ppb();
    if (!stk.empty() && H[stk.back()] == H[i]) {
      prev_eq[i] = stk.back();
      stk.ppb();
    }
    stk.pb(i);
  }
  auto bridge_cost = [&](int a, int b) -> ll {
    ll L = b - a;
    ll suminterior = P[b-1] - P[a];
    ll T = (L-1) * H[a] - suminterior;
    return Y * T + Z * L;
  };
  vector<ll> dp(N+1, LLONG_MAX);
  dp[1] = 0;
  for (int i = 2; i <= N; ++i) {
    dp[i] = dp[i-1] + X * abs(H[i] - H[i-1]);
    if (prev_eq[i] != -1) {
      int j = prev_eq[i];
      mnto(dp[i], dp[j] + bridge_cost(j, i));
    }
  }
  cout << dp[N];
}