//heavily assisted by editorial :)
#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast")

typedef long long ll;
typedef long double ld;
typedef vector<int> vi;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

const int MOD = 10007;

static int dp[51][50][50][2], dp2[51][50][50];

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, E, K;
  vi r[50], rl[50], l[50][26], d[50][26];
  cin >> N >> E >> K;
  cin.ignore();
  for (int i = 0; i < E; ++i) {
    string line;
    getline(cin, line);
    stringstream ss(line);
    int x, y;
    ss >> x >> y;
    x--; y--;
    char c;
    if (ss >> c) {
      if (isupper(c)) {
        l[x][c-'A'].pb(y);
        rl[x].pb(y);
      } else d[y][c-'a'].pb(x);
    } else {
      r[x].pb(y);
      rl[x].pb(y);
    }
  }
  for (int i = 0; i < N; ++i) dp[0][i][i][0] = dp[0][i][i][1] = 1;
  int answer = 0;
  for (int k = 1; k <= K; ++k) {
    if (k > 1) {
      for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) for (int t = 0; t < 26; ++t) for (int a : l[i][t]) for (int b : d[j][t]) {
        dp2[k][i][j] = (dp2[k][i][j] + dp[k-2][a][b][0]) % MOD;
      }
    }
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) for (int flag = 0; flag < 2; ++flag) {
      const vi &edges = flag ? rl[i] : r[i];
      for (int v : edges) dp[k][i][j][flag] = (dp[k][i][j][flag] + dp[k-1][v][j][flag]) % MOD;
      for (int t = 2; t <= k; ++t) for (int x = 0; x < N; ++x) dp[k][i][j][flag] = (dp[k][i][j][flag] + dp2[t][i][x] * dp[k-t][x][j][flag]) % MOD;
    }
    answer = (answer + dp[k][0][N-1][1]) % MOD;
  }
  cout << answer;
}