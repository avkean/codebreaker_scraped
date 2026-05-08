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
  int n, m, q;
  cin >> n >> m >> q;
  vector<vector<int>> grid(n+1, vector<int>(m+1, 0));
  while (q--) {
    int a, b, c, d;
    cin >> a >> b >> c >> d;
    grid[a][b]++;
    grid[a][d+1]--;
    grid[c+1][b]--;
    grid[c+1][d+1]++;
  }
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (i) grid[i][j] += grid[i-1][j];
      if (j) grid[i][j] += grid[i][j-1];
      if (i && j) grid[i][j] -= grid[i-1][j-1];
      cout << (grid[i][j] & 1) << ' ';
    }
    cout << '\n';
  }
}