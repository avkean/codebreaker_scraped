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

const int INF = 1e9;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vector<vector<int>> c2(N, vector<int>(N)), c5(N, vector<int>(N));
  bool haszero = 0;
  int zx = -1, zy = -1;
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ++j) {
      ll x;
      cin >> x;
      if (x == 0) {
        haszero = 1;
        zx = i;
        zy = j;
        c2[i][j] = c5[i][j] = INF;
      } else {
        while (x % 2 == 0) c2[i][j]++, x /= 2;
        while (x % 5 == 0) c5[i][j]++, x /= 5;
      }
    }
  }
  vector<vector<int>> dp2(N, vector<int>(N, INF)), dp5(N, vector<int>(N, INF));
  vector<vector<char>> p2(N, vector<char>(N)), p5(N, vector<char>(N));
  dp2[0][0] = c2[0][0];
  dp5[0][0] = c5[0][0];
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ++j) {
      if (i == 0 && j == 0) continue;
      if (i > 0 && dp2[i-1][j] + c2[i][j] < dp2[i][j]) {
        dp2[i][j] = dp2[i-1][j] + c2[i][j];
        p2[i][j] = 'D';
      }
      if (j > 0 && dp2[i][j-1] + c2[i][j] < dp2[i][j]) {
        dp2[i][j] = dp2[i][j-1] + c2[i][j];
        p2[i][j] = 'R';
      }
      if (i > 0 && dp5[i-1][j] + c5[i][j] < dp5[i][j]) {
        dp5[i][j] = dp5[i-1][j] + c5[i][j];
        p5[i][j] = 'D';
      }
      if (j > 0 && dp5[i][j-1] + c5[i][j] < dp5[i][j]) {
        dp5[i][j] = dp5[i][j-1] + c5[i][j];
        p5[i][j] = 'R';
      }
    }
  }
  int best = min(dp2[N-1][N-1], dp5[N-1][N-1]);
  if (haszero && best > 1) {
    cout << 1 << '\n';
    string path;
    path.append(zx, 'D');
    path.append(zy, 'R');
    path.append(N-1-zx, 'D');
    path.append(N-1-zy, 'R');
    cout << path;
    return 0;
  }
  cout << best << '\n';
  string path;
  int i = N-1, j = N-1;
  auto &par = (dp2[N-1][N-1] <= dp5[N-1][N-1]) ? p2 : p5;
  while (i > 0 || j > 0) {
    char c = par[i][j];
    path.pb(c);
    if (c == 'D') i--;
    else j--;
  }
  reverse(path.begin(), path.end());
  cout << path;
}