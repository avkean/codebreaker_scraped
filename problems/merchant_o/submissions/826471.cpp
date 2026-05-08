#include <bits/stdc++.h>
using namespace std;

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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, k;
  cin >> n >> k;
  multiset<ll, greater<ll>> s;
  ll ans = 0;
  for (int i = 0; i < n; ++i) {
    ll B, S;
    cin >> B >> S;
    s.insert(-B);
    s.insert(-S);
    ans += S;
    if (i >= k) {
      ans += *s.begin();
      s.erase(s.begin());
      auto it = s.end();
      --it;
      s.erase(it);
    }
  }
  int times = min(n, k);
  for (int i = 0; i < times; ++i) {
    ans += *s.begin();
    s.erase(s.begin());
  }
  cout << ans;
}