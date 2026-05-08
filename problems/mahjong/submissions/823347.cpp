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

const int MAXN = 4e5+5;

ll dp[MAXN], a[MAXN];

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int tc;
  cin >> tc;
  ll total_answer = 0;
  while (tc--) {
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i) cin >> a[i];
    if (k == 1) {
      total_answer += n;
      continue;
    }
    a[n] = 0;
    ll ans = 0, add = -1;
    bool can = 1;
    for (int i = 0; i <= n; ++i) {
      dp[i] = a[i] + (i >= k ? dp[i-k] : 0);
      if (i >= 1 && dp[i-1] > dp[i]) {
        if (dp[i-1] == dp[i]+1 && add == -1) {
          add = i;
          dp[i]++;
        } else {
          can = 0;
          break;
        }
      }
    }
    if (!can || add == -1) continue;
    for (int i = add-k; i >= 0; i -= k) {
      if (dp[i]+1 > dp[i+1]) break;
      ans++;
    }
    ans += (add != n);
    total_answer += ans;
  }
  cout << total_answer;
}