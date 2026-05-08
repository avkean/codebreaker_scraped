#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
  int n; cin >> n;
  int a[n]; for (int i =0; i < n; i++) cin >> a[i];
  int bits[n]; for (int i = 0; i < n; i++) {
    bits[i] = 0;
    int x = a[i];
    while (x > 0) {
      x/=2; bits[i]++;
    }
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0;  j < i; j++) {
      if (bits[i]/4 == bits[j]/4) cout << 1 << ' ';
      else if (bits[i]/16 == bits[j]/16) cout << 2 << ' ';
      else cout << 3 << ' ';
    }
    cout << '\n';
  }
}