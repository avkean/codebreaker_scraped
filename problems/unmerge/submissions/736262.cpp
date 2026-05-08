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
  int n;
  cin >> n;
  int m = 2*n;
  vi c(m);
  rep(i, 0, m) cin >> c[i];
  vi blocks;
  int i = 0;
  while (i < m) {
    int cm = c[i];
    int l = 1;
    int j = i+1;
    while (j < m && c[j] < cm) {
      ++l;
      ++j;
    }
    blocks.pb(l);
    i = j;
  }
  vector<char> dp(n+1, 0);
  dp[0] = 1;
  for (int b : blocks) {
    for (int s = n; s >= b; --s) {
      if (dp[s-b]) dp[s] = 1;
    }
  }
  cout << (dp[n] ? "Yes" : "No");
}