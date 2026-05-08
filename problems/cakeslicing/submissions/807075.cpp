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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, T;
  cin >> N >> T;
  vector<double> a(N);
  for (int i = 0; i < N; ++i) {
    ll x;
    cin >> x;
    a[i] = (double)x;
  }
  sort(a.begin(), a.end(), greater<double>());
  mnto(T, N);
  vector<vector<double>> dp(N+1, vector<double>(T+1, 0.0));
  for (int i = 1; i <= N; ++i) {
    double s = a[i-1];
    dp[i][0] = dp[i-1][0] + s;
    for (int r = 1; r <= T; ++r) {
      double A = dp[i-1][r];
      double B = dp[i-1][r-1];
      double m = (s+A-B) * 0.5;
      if (m < 0.0) m = 0.0;
      double half = s * 0.5;
      if (m > half) m = half;
      double val1 = m+B;
      double val2 = s-m+A;
      dp[i][r] = min(val1, val2);
    }
  }
  cout.setf(ios::fixed); cout << setprecision(6) << dp[N][T];
}