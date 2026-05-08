#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;

#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define lb lower_bound
#define ub upper_bound
#define all(a) a.begin(), a.end()
#define sr(a) sort(all(a))
#define sz(a) a.size()
#define lbv(a, x) lb(all(a), x)
#define ubv(a, x) ub(all(a), x)
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)

#define input(x) scanf("%lld", &x)
#define input2(x, y) scanf("%lld %lld", &x, &y)
#define input3(x, y, z) scanf("%lld %lld %lld", &x, &y, &z)
#define inputv(x) rep(i, 0, sz(x)) input(x[i])
#define output(x) printf("%lld ", x)
#define output2(x, y) printf("%lld %lld", x, y)
#define output3(x, y, z) printf("%lld %lld %lld", x, y, z)
#define outputv(x) rep(i, 0, sz(x)) output(x[i])

const ll INF1 = 1e18;
const ll INF2 = 1e15;
const ll INF3 = 1e14;
const ll XMIN = -1e9, XMAX = 1e9;
const ll LMIN = LLONG_MIN, LMAX = LLONG_MAX;
const int IMIN = INT_MIN, IMAX = INT_MAX;

const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int h, w, x, y, k;
  cin >> h >> w >> x >> y >> k;
  vector<vi> vis(h, vi(w));
  rep(i, 0, h) {
    rep(j, 0, w) cin >> vis[i][j];
  }
  queue<pii> q;
  vis[x][y] = 1;
  q.emplace(x, y);
  vi res(k+1, 0);
  res[0] = 1;
  rep(t, 1, k+1) {
    int size = sz(q);
    if (size == 0) {
      if (res[t-1]) res[t] = res[t-2];
      continue;
    }
    int cnt = 0;
    while (size--) {
      auto [x, y] = q.front(); q.pop();
      rep(d, 0, 4) {
        int nx = x+dx[d], ny = y+dy[d];
        if (nx < 0 || nx >= h || ny < 0 || ny >= w || vis[nx][ny]) continue;
        vis[nx][ny]++;
        q.emplace(nx, ny);
        cnt++;
      }
    }
    res[t] = cnt + res[t-2];
  }
  rep(i, 1, k+1) cout << res[i] << '\n';
}