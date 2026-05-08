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
  vector<int> w(26);
  for (int i = 0; i < 26; ++i) cin >> w[i];
  string s;
  cin >> s;
  int n = s.size();
  vector<ll> P(n+1, 0);
  for (int i = 1; i <= n; ++i) P[i] = P[i-1] + w[s[i-1]-'a'];
  vector<vector<int>> pos(26);
  for (int i = 1; i <= n; ++i) pos[s[i-1]-'a'].pb(i);
  ll ans = 0;
  for (int c = 0; c < 26; ++c) {
    if (pos[c].empty()) continue;
    unordered_map<ll, int> mp;
    mp.reserve(pos[c].size()*2 + 10);
    mp.max_load_factor(0.7f);
    for (int idx : pos[c]) {
      ++mp[P[idx-1]];
      auto it = mp.find(P[idx]);
      if (it != mp.end()) ans += (ll)it->sc;
    }
  }
  cout << ans;
}