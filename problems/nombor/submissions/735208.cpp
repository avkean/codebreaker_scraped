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
  ll n;
  cin >> n;
  ll ans = INF1, j = 1e6;
  auto f = [&](ll a, ll b) {
    return (a*a*a+a*a*b+a*b*b+b*b*b);
  };
  rep(i, 0, 1e6+1) {
    while (f(i, j) >= n && j >= 0) {
        mnto(ans, f(i, j));
        j--;
    }
  }
  cout << ans;
}