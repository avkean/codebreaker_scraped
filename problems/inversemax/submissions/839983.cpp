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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  int M = 1 << N;
  vector<ll> H(M);
  for (int i = 0; i < M; ++i) cin >> H[i];
  vector<ll> dp = H;
  for (int bit = 0; bit < N; ++bit) for (int mask = 0; mask < M; ++mask) if (mask & (1<<bit)) mxto(dp[mask], dp[mask ^ (1<<bit)]);
  for (int mask = 0; mask < M; ++mask) if (dp[mask] != H[mask]) {
    cout << "NO";
    return 0;
  }
  cout << "YES\n";
  for (int i = 0; i < M; ++i) cout << H[i] << ' ';
}