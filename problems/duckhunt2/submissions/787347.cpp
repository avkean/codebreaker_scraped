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
  int N, K;
  cin >> N >> K;
  vector<ll> M(N), D(K);
  for (int i = 0; i < N; ++i) cin >> M[i];
  for (int i = 0; i < K; ++i) cin >> D[i];
  auto can = [&](ll P, vector<int>* par = nullptr, vector<char>* how = nullptr) {
    vector<int> dp(N+2, -2);
    dp[0] = -1;
    if (par) {
      par->assign(N+2, -1);
      how->assign(N+2, '?');
    }
    for (int i = 0; i < N; ++i) {
      if (dp[i] == -2) continue;
      int j = dp[i];
      if (j == K-1 || D[j+1] >= M[i] - P) {
        int nj = upper_bound(D.begin(), D.end(), M[i]) - D.begin() - 1;
        if (dp[i+1] < nj) {
          dp[i+1] = nj;
          if (par) {
            (*par)[i+1] = i;
            (*how)[i+1] = 'L';
          }
        }
      }
      if (j == K-1 || D[j+1] >= M[i]) {
        int nj = upper_bound(D.begin(), D.end(), M[i] + P) - D.begin() - 1;
        if (dp[i+1] < nj) {
          dp[i+1] = nj;
          if (par) {
            (*par)[i+1] = i;
            (*how)[i+1] = 'R';
          }
        }
      }
      if (i+1 < N) {
        if (j == K-1 || D[j+1] >= M[i+1] - P) {
          int nj = upper_bound(D.begin(), D.end(), M[i] + P) - D.begin() - 1;
          if (dp[i+2] < nj) {
            dp[i+2] = nj;
            if (par) {
              (*par)[i+2] = i;
              (*how)[i+2] = 'B';
            }
          }
        }
      }
    }
    return dp[N] == K-1;
  };
  ll lo = 0, hi = 1e9, ans = -1;
  while (lo <= hi) {
    ll mid = (lo + hi) >> 1;
    if (can(mid)) {
      ans = mid;
      hi = mid-1;
    } else lo = mid+1;
  }
  if (ans == -1) {
    cout << -1;
    return 0;
  }
  vector<int> par;
  vector<char> how;
  can(ans, &par, &how);
  string res(N, 'L');
  int cur = N;
  while (cur > 0) {
    if (how[cur] == 'L' || how[cur] == 'R') {
      res[cur-1] = how[cur];
      cur = par[cur];
    } else if (how[cur] == 'B') {
      res[cur-2] = 'R';
      res[cur-1] = 'L';
      cur = par[cur];
    } else cur--;
  }
  cout << ans << '\n' << res;
}