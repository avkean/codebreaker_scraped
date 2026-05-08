#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

static const ull LIM = 1e18;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  ull M;
  cin >> N >> M;
  vector<vector<ull>> dp(N+1, vector<ull>(N+1, 0));
  dp[0][0] = 1;
  for (int len = 1; len <= N; ++len) {
    for (int bal = 0; bal <= N; ++bal) {
      ull ways = 0;
      if (bal + 1 <= N) ways += dp[len-1][bal+1];
      if (bal > 0) ways += dp[len-1][bal-1];
      dp[len][bal] = min(ways, LIM+1);
    }
  }
  string result;
  int bal = 0, rem = N;
  while (rem > 0) {
    ull countwithopen = 0;
    if (bal <= rem - 2) countwithopen = dp[rem-1][bal+1];
    if (countwithopen >= M) {
      result.pb('(');
      bal++;
    } else {
      M -= countwithopen;
      result.pb(')');
      bal--;
    }
    rem--;
  }
  cout << result;
}