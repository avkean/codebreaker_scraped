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

const ll INF = (ll)4e18;

int N, K;
vector<ll> L;
ll cost[5005][5005];
ll dp[2][5005];

void compute(int cur, int prev, int l, int r, int optL, int optR) {
  if (l > r) return;
  int mid = (l+r) >> 1;
  pair<ll, int> best = {INF, -1};
  for (int p = optL; p <= min(mid-1, optR); ++p) {
    ll val = dp[prev][p] + cost[p+1][mid];
    if (val < best.fr) best = {val, p};
  }
  dp[cur][mid] = best.fr;
  int opt = best.sc;
  compute(cur, prev, l, mid-1, optL, opt);
  compute(cur, prev, mid+1, r, opt, optR);
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N >> K;
  L.resize(N+1);
  for (int i = 1; i <= N; ++i) cin >> L[i];
  sort(L.begin()+1, L.end());
  vector<ll> pref(N+1, 0);
  for (int i = 1; i <= N; ++i) pref[i] = pref[i-1] + L[i];
  for (int i = 1; i <= N; ++i) for (int j = i; j <= N; ++j) {
    int mid = (i+j) >> 1;
    ll left = L[mid] * (mid-i) - (pref[mid-1] - pref[i-1]);
    ll right = (pref[j] - pref[mid]) - L[mid] * (j-mid);
    cost[i][j] = left + right;
  }
  for (int i = 0; i <= N; ++i) dp[0][i] = INF;
  dp[0][0] = 0;
  for (int k = 1; k <= K; ++k) {
    int cur = k & 1;
    int prev = cur ^ 1;
    for (int i = 0; i <= N; ++i) dp[cur][i] = INF;
    compute(cur, prev, 1, N, 0, N-1);
    dp[cur][0] = 0;
  }
  cout << dp[K & 1][N];
}