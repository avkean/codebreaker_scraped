#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
  int n; cin >> n;
  int A[n];
  for (int i = 0; i < n; i++) cin >> A[i];
  pair<int, int> B[n];
  B[0].second = A[0];
  for (int i = 1; i < n; i++) B[i].second = B[i-1].second + A[i];
  for (int i = 0; i < n; i++) cin >> B[i].first;
  sort(B, B+n);
  int sold = 0, tot = 0;
  for (int i = n-1; i >= 0; i--) {
    if (sold >= B[i].second) {
      continue;
    } else {
      tot = tot + (B[i].second-sold)*B[i].first;
      sold = B[i].second;
    }
  }
  cout << tot;
}