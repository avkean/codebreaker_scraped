#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  int N, a, ans = 0;
  
  cin >> N;
  
  for (int i = 0; i < N; i++) {
    cin >> a;
    if (a == ans + 1) {
      ans += 1;
    }
  }
  
  cout << ans;
}