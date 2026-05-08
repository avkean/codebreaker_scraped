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

const ll INF = (1ll<<60);

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M;
  cin >> N >> M;
  vector<int> X(N);
  for (int i = 0; i < N; ++i) cin >> X[i];
  vector<ll> C(M+1);
  for (int i = 1; i <= M; ++i) cin >> C[i];
  for (int i = M-1; i >= 1; --i) mnto(C[i], C[i+1]);
  sort(X.begin(), X.end());
  vector<ll> dp(N+1, INF);
  dp[0] = 0;
  for (int i = 1; i <= N; ++i) for (int j = 1; j <= i; ++j) mnto(dp[i], dp[j-1] + C[X[i-1] - X[j-1] + 1]);
  cout << dp[N];
}