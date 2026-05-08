#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;

  int mx = 0, mn = 1e9 + 9, cnt = 0;
  for (int i = 0; i < n; ++i) {
    int x;
    cin >> x;
    
    int d = x - mn;
    if (d > mx) {
      mx = d;
      cnt = 1;
    } else if (d == mx) {
      cnt++;
    }
    mn = min(mn, x);
  }
  cout << cnt << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}