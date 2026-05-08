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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, e;
  cin >> n >> e;
  vector<pair<int, pii>> g(e);
  rep(i, 0, e) cin >> g[i].sc.fr >> g[i].sc.sc >> g[i].fr;
  sr(g);
  int dp[n];
  rep(i, 0, n) dp[i] = 1;
  for (auto it : g) {
    int a = it.sc.fr;
    int b = it.sc.sc;
    int st = dp[a];
    mxto(dp[a], dp[b] + 1);
    mxto(dp[b], st + 1);
  }
  cout << *max_element(dp, dp + n) - 1;
}