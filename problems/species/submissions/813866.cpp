#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast")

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

static const ll MOD = 676767676;

struct Bucket {
  ll cnt = 0;
  ll sum_l2 = 0;
  ll sum_l3 = 0;
};

ll dp[500005], ps[500005];
vector<int> add_at[500005], remove_at[500005];

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m, i;
  cin >> n >> m;
  for (int i = 0; i < m; ++i) {
    int L, R;
    cin >> L >> R;
    L += 2;
    R += 2;
    add_at[L].pb(R);
    remove_at[R].pb(L);
  }
  dp[0] = dp[1] = ps[0] = ps[1] = 0;
  dp[2] = ps[2] = 1;
  deque<Bucket> dq(4);
  for (int idx = 0; idx < n; ++idx) {
    i = idx+3;
    dq.pf(dq.back());
    dq.ppb();
    for (int R : add_at[i]) {
      dq[0].cnt++;
      dq[0].sum_l2 = (dq[0].sum_l2 + ps[i-2]) % MOD;
      dq[0].sum_l3 = (dq[0].sum_l3 + ps[i-3]) % MOD;
    }
    dp[i] = dp[i-1];
    dp[i] = (dp[i] + ps[i-2] * dq[0].cnt % MOD - dq[0].sum_l2 + MOD) % MOD;
    dp[i] = (dp[i] + ps[i-2] * dq[1].cnt % MOD + dq[1].sum_l3) % MOD;
    dp[i] = (dp[i] + ps[i-2] * dq[2].cnt % MOD + dq[2].sum_l2) % MOD;
    dp[i] = (dp[i] + ps[i-2] * dq[3].cnt % MOD - dq[3].sum_l3 + MOD) % MOD;
    ps[i] = (dp[i] - ps[i-2] + MOD) % MOD;
    for (int L : remove_at[i]) {
      int cls = (i - L) & 3;
      dq[cls].cnt--;
      dq[cls].sum_l2 = (dq[cls].sum_l2 - ps[L-2] + MOD) % MOD;
      dq[cls].sum_l3 = (dq[cls].sum_l3 - ps[L-3] + MOD) % MOD;
    }
  }
  cout << dp[n+2];
}