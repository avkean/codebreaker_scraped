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

const ll INF1 = 1e18;
const ll INF2 = 1e15;
const ll INF3 = 1e14;
const ll XMIN = -1e9, XMAX = 1e9;
const ll LMIN = LLONG_MIN, LMAX = LLONG_MAX;
const int IMIN = INT_MIN, IMAX = INT_MAX;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int q;
  set<ll> a, b;
  cin >> q;
  while (q--) {
    string op;
    char s;
    ll x;
    cin >> op >> s >> x;
    if (op == "insert") {
      if (s == 'A') a.insert(x);
      else b.insert(x);
    } else {
      if (s == 'A') a.erase(x);
      else b.erase(x);
    }
    if (a.empty() || b.empty()) {
      cout << "impossible\n";
      continue;
    }
    ll c = *a.begin(), d = *a.rbegin(), e = *b.begin(), f = *b.rbegin();
    ll ans = LMIN;
    mxto(ans, c*e);
    mxto(ans, c*f);
    mxto(ans, d*e);
    mxto(ans, d*f);
    cout << ans << '\n';
  }
}