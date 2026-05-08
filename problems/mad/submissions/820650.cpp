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
  int tc;
  cin >> tc;
  ll total_answer = 0;
  while (tc--) {
    int n;
    cin >> n;
    vector<int> a(n+1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    if (n == 0) continue;
    vector<int> prv(n+1), nxt(n+1);
    for (int i = 1; i <= n; ++i) {
      prv[i] = (i == 1 ? -1 : i-1);
      nxt[i] = (i == n ? -1 : i+1);
    }
    const int INF = 1e9;
    vector<int> death(n+1, INF);
    deque<int> cur;
    for (int i = 1; i <= n; ++i) {
      bool diff = 0;
      if (prv[i] != -1 && a[prv[i]] != a[i]) diff = 1;
      if (nxt[i] != -1 && a[nxt[i]] != a[i]) diff = 1;
      if (diff) {
        death[i] = 1;
        cur.pb(i);
      }
    }
    vector<char> alive(n+1, -1);
    int day = 1;
    while (!cur.empty()) {
      vector<int> to_remove;
      while (!cur.empty()) {
        int x = cur.front();
        cur.ppf();
        if (death[x] != day) continue;
        to_remove.pb(x);
      }
      if (to_remove.empty()) {
        ++day;
        continue;
      }
      for (int x : to_remove) alive[x] = 0;
      vector<pair<int, int>> newpairs;
      for (int x : to_remove) {
        int l = prv[x], r = nxt[x];
        if (l != -1) nxt[l] = r;
        if (r != -1) prv[r] = l;
        if (l != -1 && r != -1) newpairs.pb({l, r});
      }
      for (auto &pr : newpairs) {
        int l = pr.fr, r = pr.sc;
        if (!alive[l] || !alive[r]) continue;
        if (a[l] != a[r]) {
          if (death[l] == INF) { death[l] = day + 1; cur.pb(l); }
          if (death[r] == INF) { death[r] = day + 1; cur.pb(r); }
        }
      }
      ++day;
    }
    ll survivors = 0;
    for (int i = 1; i <= n; ++i) if (alive[i]) ++survivors;
    total_answer += survivors;
  }
  cout << total_answer;
}