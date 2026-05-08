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

const int N = 202, L = 60;
int n;
ll m, a[N], dp2[2][N], dp1[2][N][N];

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n >> m;
  for (int i = 1; i <= n; ++i) cin >> a[i], a[i] += a[i-1];
  setval(dp1[0], 192);
  setval(dp2[0], 192);
  dp2[0][n] = dp2[0][n+1] = 0;
  for (int i = 0; i <= n; ++i) dp1[0][i+1][i] = dp1[0][i][i] = 0;
  for (int i = 0; i < L; ++i) {
    setval(dp1[1], 192);
    for (int j = 1; j <= n+1; ++j)
      for (int k = j-1; k <= n; ++k)
        for (int l = j-1; l <= k; ++l)
          mxto(dp1[1][j][k], dp1[0][j][l] + dp1[0][l+1][k] + a[k] - a[l]);
    if ((m >> i) & 1) {
      setval(dp2[1], 192);
      for (int j = 1; j <= n+1; ++j)
        for (int k = j-1; k <= n; ++k)
          mxto(dp2[1][j], dp1[0][j][k] + dp2[0][k+1] + a[n] - a[k]);
      memcpy(dp2[0], dp2[1], sizeof(dp2[1]));
    }
    memcpy(dp1[0], dp1[1], sizeof(dp1[1]));
  }
  cout << dp2[0][1];
}