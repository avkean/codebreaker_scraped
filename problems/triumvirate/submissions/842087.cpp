//reporter :)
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

static const int MOD = 1e9+7;
static const int MAXN = 1e5;
static const int MAXH = 450;

int n;
int dp[MAXN+1][MAXH+2];

inline int addmod(int a, int b) {
  a += b;
  if (a >= MOD) a -= MOD;
  if (a < 0) a += MOD;
  return a;
}

int solve(int bricks, int h) {
  if (bricks < 0) return 0;
  if ((ll)h * (h+1) / 2 > bricks) return 0;
  int &ans = dp[bricks][h];
  if (ans != -1) return ans;
  ans = 0;
  if (h == 1) ans = addmod(ans, (ll)solve(bricks-1, h) * 2 % MOD);
  else if (h == 2) {
    ll val = (ll)solve(bricks-2, 1) * 2 % MOD;
    val = (val - solve(bricks-2, 2)) % MOD;
    ans = addmod(ans, val);
  } else ans = addmod(ans, solve(bricks-h, h-1));
  ans = addmod(ans, solve(bricks, h+1));
  return ans;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  setval(dp, -1);
  dp[1][1] = 3;
  dp[2][1] = 6;
  cout << solve(n, 1);
}