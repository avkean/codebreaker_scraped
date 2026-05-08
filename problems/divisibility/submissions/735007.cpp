#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef deque<int> dqi;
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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, k;
  cin >> n >> k;
  vi a(n);
  rep(i, 0, n) cin >> a[i];
  auto mod = [&](int x) {
    x %= k;
    if (x < 0) x += k;
    return x;
  };
  vector<bool> dp(k, 0);
  dp[mod(a[0])] = 1;
  rep(i, 1, n) {
    vector<bool> next(k, 0);
    rep(r, 0, k) if (dp[r]) {
        int add = mod(r+a[i]);
        int sub = mod(r-a[i]);
        next[add] = 1;
        next[sub] = 1;
    }
    dp.swap(next);
  }
  if (dp[0]) cout << "Divisible";
  else cout << "Not divisible";
}