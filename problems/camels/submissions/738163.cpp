#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef deque<int> dqi;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;

#define ppf pop_front
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define all(a) a.begin(), a.end()
#define sr(a) sort(all(a))
#define sz(a) a.size()
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)

const ll INF1 = 1e18;
const ll INF2 = 1e15;
const ll INF3 = 1e14;

ll n;
vll ft;

ll ls(ll x) {
  return (x & (-x));
}

void up(ll p, ll v) {
  for (; p <= n; p += ls(p)) ft[p] += v;
}

ll query(ll p) {
  ll sum = 0;
  for (; p; p -= ls(p)) sum += ft[p];
  return sum;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  vll a(n+1), b(n+1), c(n+1), pos(n+1);
  rep(i, 1, n+1) cin >> a[i];
  rep(i, 1, n+1) cin >> b[i];
  rep(i, 1, n+1) cin >> c[i];
  ll ans = 0;
  ft.assign(n+1, 0);
  rep(i, 1, n+1) up(i, 1), pos[a[i]] = i;
  rep(i, 1, n+1) {
    ans += query(pos[b[i]]-1);
    up(pos[b[i]], -1);
  }
  ft.assign(n+1, 0);
  rep(i, 1, n+1) up(i, 1), pos[b[i]] = i;
  rep(i, 1, n+1) {
    ans += query(pos[c[i]]-1);
    up(pos[c[i]], -1);
  }
  ft.assign(n+1, 0);
  rep(i, 1, n+1) up(i, 1), pos[c[i]] = i;
  rep(i, 1, n+1) {
    ans += query(pos[a[i]]-1);
    up(pos[a[i]], -1);
  }
  cout << ((n*(n-1)-ans)>>1);
}