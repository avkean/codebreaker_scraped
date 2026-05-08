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

const int MOD = 1e9+7;

int addmod(int a, int b) { a += b; if (a >= MOD) a -= MOD; return a; }
int submod(int a, int b) { a -= b; if (a < 0) a += MOD; return a; }

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vector<int> L(N+1), R(N+1);
  int M = 0;
  for (int i = 1; i <= N; ++i) {
    cin >> L[i] >> R[i];
    mxto(M, R[i]);
  }
  int D = 2*M+1;
  int offset = M;
  vector<vector<vector<int>>> dp(N+1, vector<vector<int>>(N+1, vector<int>(D, 0)));
  dp[0][0][offset] = 1;
  for (int t = 1; t <= N; ++t) {
    for (int a = 0; a <= t; ++a) {
      int b = t-a;
      if (a > N || b > N) continue;
      vector<int> prefA, prefB;
      if (a > 0) {
        prefA.assign(D, 0);
        prefA[0] = dp[a-1][b][0];
        for (int i = 1; i < D; ++i) prefA[i] = addmod(prefA[i-1], dp[a-1][b][i]);
      }
      if (b > 0) {
        prefB.assign(D, 0);
        prefB[0] = dp[a][b-1][0];
        for (int i = 1; i < D; ++i) prefB[i] = addmod(prefB[i-1], dp[a][b-1][i]);
      }
      for (int idx = 0; idx < D; ++idx) {
        int d = idx - offset;
        if (d == 0) {
          dp[a][b][idx] = 0;
          continue;
        }
        ll ways = 0;
        if (a > 0) {
          int low = max(-M, d-R[a]);
          int high = min(0, d-L[a]);
          if (low <= high) {
            int li = low + offset;
            int ri = high + offset;
            int sum = prefA[ri];
            if (li > 0) sum = submod(sum, prefA[li-1]);
            ways += sum;
          }
        }
        if (b > 0) {
          int k = N-b+1;
          int low = max(1, d+L[k]);
          int high = min(M, d+R[k]);
          if (low <= high) {
            int li = low + offset;
            int ri = high + offset;
            int sum = prefB[ri];
            if (li > 0) sum = submod(sum, prefB[li-1]);
            ways += sum;
          }
        }
        dp[a][b][idx] = (int)(ways % MOD);
      }
    }
  }
  int ans = 0;
  for (int a = 0; a <= N; ++a) {
    int b = N - a;
    for (int idx = 0; idx < D; ++idx) ans = addmod(ans, dp[a][b][idx]);
  }
  cout << ans;
}