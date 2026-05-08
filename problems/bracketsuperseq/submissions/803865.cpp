#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
#define iii tuple<int, int, int>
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

int vis[205][205][205];
iii trace[205][205][205];

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  string s, t;
  cin >> s >> t;
  int m = s.size(), n = t.size();
  s = " " + s;
  t = " " + t;
  queue<iii> q;
  q.emplace(0, 0, 0);
  trace[0][0][0] = {0, 0, 0};
  while (!q.empty()) {
    int x, y, deg;
    tie(x, y, deg) = q.front();
    q.pop();
    int nx = x + (s[x+1] == '(');
    int ny = y + (t[y+1] == '(');
    int ndeg = deg + 1;
    if (deg <= m + n && !vis[nx][ny][ndeg]) {
      vis[nx][ny][ndeg] = 1;
      q.emplace(nx, ny, ndeg);
      trace[nx][ny][ndeg] = {x, y, deg};
    }
    nx = x + (s[x+1] == ')');
    ny = y + (t[y+1] == ')');
    ndeg = deg - 1;
    if (ndeg >= 0 && !vis[nx][ny][ndeg]) {
      vis[nx][ny][ndeg] = 1;
      q.emplace(nx, ny, ndeg);
      trace[nx][ny][ndeg] = {x, y, deg};
    }
  }
  int x = m, y = n, deg = 0;
  string ans;
  while (x || y || deg) {
    int px, py, pdeg;
    tie(px, py, pdeg) = trace[x][y][deg];
    if (pdeg < deg) ans.pb('(');
    else ans.pb(')');
    x = px; y = py; deg = pdeg;
  }
  reverse(ans.begin(), ans.end());
  cout << ans.size() << '\n' << ans;
}