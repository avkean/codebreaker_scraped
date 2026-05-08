#include <bits/stdc++.h>
using namespace std;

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

const ll INF = (1ll<<62);

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, K;
  cin >> n >> K;
  vector<int> a(n+1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  if (K >= n) {
    cout << 0;
    return 0;
  }
  vector<ll> dp_prev(n+1, INF), dp_cur(n+1, INF);
  vector<int> cnt(n+1, 0);
  ll cost = 0;
  int curL = 1, curR = 0;
  auto add = [&](int idx) {
    cost += cnt[a[idx]];
    ++cnt[a[idx]];
  };
  auto remove = [&](int idx) {
    --cnt[a[idx]];
    cost -= cnt[a[idx]];
  };
  auto moveTo = [&](int L, int R) {
    while (curL > L) add(--curL);
    while (curR < R) add(++curR);
    while (curL < L) remove(curL++);
    while (curR > R) remove(curR--);
  };
  fill(cnt.begin(), cnt.end(), 0);
  cost = 0; curL = 1; curR = 0;
  for (int i = 1; i <= n; ++i) {
    moveTo(1, i);
    dp_prev[i] = cost;
  }
  dp_prev[0] = 0;
  function<void(int, int, int, int)> compute = [&](int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    ll bestVal = INF;
    int bestK = -1, end = min(mid-1, optr);
    for (int j = optl; j <= end; ++j) {
      moveTo(j+1, mid);
      ll cand = dp_prev[j] + cost;
      if (cand < bestVal) {
        bestVal = cand;
        bestK = j;
      }
    }
    dp_cur[mid] = bestVal;
    if (l == r) return;
    if (bestK == -1) bestK = optl;
    compute(l, mid-1, optl, bestK);
    compute(mid+1, r, bestK, optr);
  };
  for (int t = 2; t <= K; ++t) {
    for (int i = 0; i < t; ++i) dp_cur[i] = INF;
    fill(cnt.begin(), cnt.end(), 0);
    cost = 0; curL = 1; curR = 0;
    compute(t, n, t-1, n-1);
    dp_prev.swap(dp_cur);
  }
  cout << dp_prev[n];
}